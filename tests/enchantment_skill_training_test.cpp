#include <functional>
#include <memory>
#include <string>

#include "cata_catch.h"
#include "cata_scope_helpers.h"
#include "character.h"
#include "flexbuffer_json.h"
#include "json_loader.h"
#include "magic_enchantment.h"
#include "pimpl.h"
#include "player_helpers.h"
#include "skill.h"
#include "type_id.h"

static const skill_id skill_fabrication( "fabrication" );

// Grant `guy` the enchantment described by `json`, loading it through the production JSON
// parser so the data-layer contract is exercised rather than bypassed.  enchantment::load
// treats an unrecognised "value" name as a hard error, so a missing enum-to-string case
// would surface here as a thrown JsonError rather than as a silent loss of behavior.
static void grant_enchantment( Character &guy, const std::string &json )
{
    JsonObject jo = json_loader::from_string( json );
    enchantment ench;
    REQUIRE_NOTHROW( ench.load( jo ) );
    guy.enchantment_cache->force_add( ench, guy );
}

// Practice `sk` once for `amount` and return the change in raw practical experience.
//
// Focus is re-pinned immediately before the practice call because Character::practice drains
// the focus pool, costing roughly a point of displayed focus per call at these magnitudes.
// Letting focus decay would scale a later measurement by 99/100 instead of by 1 and so break
// the exact comparisons below.
static int practice_xp_delta( Character &guy, const skill_id &sk, int amount )
{
    guy.set_focus( 100 );
    REQUIRE( guy.get_focus() == 100 );
    const int before = guy.get_skill_level_object( sk ).exercise( true );
    guy.practice( sk, amount );
    const int after = guy.get_skill_level_object( sk ).exercise( true );
    return after - before;
}

// Raw theoretical (knowledge) experience, the second observable the requirement names.  Both
// observables must be read raw; the scaled forms divide by a level-dependent factor.
static int knowledge_xp( const Character &guy, const skill_id &sk )
{
    return guy.get_skill_level_object( sk ).knowledgeExperience( true );
}

TEST_CASE( "Enchantment_SKILL_TRAINING_MULTIPLIER_test", "[magic][enchantments][skill]" )
{
    clear_avatar();
    Character &guy = get_player_character();
    // clear_avatar() does not rebuild the enchantment cache, so rebuild it explicitly: this
    // test must start from the identity default whatever ran before it in the same binary.
    guy.recalculate_enchantment_cache();

    // The enchantment values granted below are injected straight into the avatar's cache, and
    // the avatar outlives this test case.  Neither clear_avatar() nor Catch2's own listeners
    // drop an injected value, so cleanup has to be unconditional rather than a statement at
    // the end of the body: a failed REQUIRE inside a helper, or a throw out of production
    // practice code, would otherwise leave a stale multiplier visible to every later test in
    // the same binary.  Restoring from a scope guard covers the normal path and every
    // unwinding path with one construct.
    const on_out_of_scope restore_enchantment_cache( [&guy]() {
        guy.recalculate_enchantment_cache();
    } );

    // Preconditions the expected values depend on.  fabrication is a non-combat skill, so the
    // PACIFIST branch stays inert, and a cleared avatar carries no traits, so SAVANT does too.
    REQUIRE( guy.get_int() == 8 );
    REQUIRE( static_cast<int>( guy.get_skill_level( skill_fabrication ) ) == 0 );
    REQUIRE( guy.get_skill_level_object( skill_fabrication ).exercise( true ) == 0 );
    REQUIRE( guy.get_skill_level_object( skill_fabrication ).isTraining() );

    INFO( "No SKILL_TRAINING_MULTIPLIER source: practical experience is unscaled" );
    int knowledge_mark = knowledge_xp( guy, skill_fabrication );
    const int baseline = practice_xp_delta( guy, skill_fabrication, 10 );
    const int knowledge_baseline = knowledge_xp( guy, skill_fabrication ) - knowledge_mark;
    CAPTURE( baseline );
    CAPTURE( knowledge_baseline );
    // A positive baseline also proves training is not globally disabled, which would let the
    // ratio assertion below pass vacuously on 0 == 2 * 0.
    REQUIRE( baseline > 0 );
    CHECK( baseline == 1000 );
    CHECK( knowledge_baseline == baseline );

    INFO( "Grant SKILL_TRAINING_MULTIPLIER with multiply = 1.0" );
    const std::string double_json =
        R"({ "values": [ { "value": "SKILL_TRAINING_MULTIPLIER", "multiply": 1.0 } ] })";
    grant_enchantment( guy, double_json );

    knowledge_mark = knowledge_xp( guy, skill_fabrication );
    const int doubled = practice_xp_delta( guy, skill_fabrication, 10 );
    const int knowledge_doubled = knowledge_xp( guy, skill_fabrication ) - knowledge_mark;
    CAPTURE( doubled );
    CAPTURE( knowledge_doubled );
    // Stated as a ratio so that option or focus defaults drifting cannot break it: any common
    // factor cancels between the two measurements.
    CHECK( doubled == 2 * baseline );
    CHECK( knowledge_doubled == 2 * knowledge_baseline );

    INFO( "Rebuilding the enchantment cache drops the granted value" );
    guy.recalculate_enchantment_cache();

    knowledge_mark = knowledge_xp( guy, skill_fabrication );
    const int restored = practice_xp_delta( guy, skill_fabrication, 10 );
    const int knowledge_restored = knowledge_xp( guy, skill_fabrication ) - knowledge_mark;
    CAPTURE( restored );
    CAPTURE( knowledge_restored );
    // The identity default is a property of the absent-key accessors rather than of a branch
    // written for it, so it is asserted on both observables rather than assumed.
    CHECK( restored == baseline );
    CHECK( knowledge_restored == knowledge_baseline );

    // The modifier is applied upstream of both positive-amount guards in Character::practice,
    // so an enchantment that scales training to zero or below is filtered out instead of
    // driving a non-positive value into SkillLevel::train, which would report an error.
    INFO( "A multiply of -1.0 suppresses the gain rather than reaching SkillLevel::train" );
    const std::string suppress_json =
        R"({ "values": [ { "value": "SKILL_TRAINING_MULTIPLIER", "multiply": -1.0 } ] })";
    grant_enchantment( guy, suppress_json );

    const int suppressed = practice_xp_delta( guy, skill_fabrication, 10 );
    CAPTURE( suppressed );
    CHECK( suppressed == 0 );

    // A multiply below -1.0 exercises a different intermediate value: the modified amount comes
    // out negative rather than exactly zero.  The same two guards filter it, so SkillLevel::train
    // still never sees the negative amount that its own "train() called with negative xp"
    // diagnostic exists to report.  The cache is rebuilt first because force_add accumulates
    // multipliers additively, which would otherwise fold this value into the previous one.
    INFO( "A multiply below -1.0 is filtered by the same guards" );
    guy.recalculate_enchantment_cache();
    const std::string negative_json =
        R"({ "values": [ { "value": "SKILL_TRAINING_MULTIPLIER", "multiply": -2.0 } ] })";
    grant_enchantment( guy, negative_json );

    const int negated = practice_xp_delta( guy, skill_fabrication, 10 );
    CAPTURE( negated );
    CHECK( negated == 0 );

    // All of the above is reachable only through the exact token.  enchantment::load rejects an
    // unrecognised value name outright instead of dropping it silently, so a lost or misspelled
    // enum-to-string case cannot quietly degrade this enchantment into a no-op.
    INFO( "An unrecognised value name is rejected rather than ignored" );
    const std::string unknown_json =
        R"({ "values": [ { "value": "SKILL_TRAINING_MULTIPLIER_", "multiply": 1.0 } ] })";
    JsonObject unknown_jo = json_loader::from_string( unknown_json );
    enchantment unknown_ench;
    CHECK_THROWS( unknown_ench.load( unknown_jo ) );

    // restore_enchantment_cache drops every injected value as this scope ends, on this path and
    // on each early exit above, so nothing leaks into the tests that run after this one.
}
