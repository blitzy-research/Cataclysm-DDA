# Blitzy Project Guide — `SKILL_TRAINING_MULTIPLIER` Enchantment Channel (Cataclysm-DDA)

> **Repository** `Cataclysm-DDA` · **Branch** `blitzy-fc167f32-38dd-47dd-aee4-1b2557a3f1ce` · **HEAD** `3e48b96a0c` · **Base** `origin/master` @ `f38c2fbae3`
> **Diff** 4 files, +136 / −0 · **Commits** 7 (all `Blitzy Agent <agent@blitzy.com>`) · **Working tree** clean
> **Brand key** — Completed / AI work = **Dark Blue `#5B39F3`** · Remaining / not completed = **White `#FFFFFF`** · Headings & accents = Violet-Black `#B23AF2` · Highlights = Mint `#A8FDD9`

---

## 1. Executive Summary

### 1.1 Project Overview

This project adds one new enchantment modifier channel, `SKILL_TRAINING_MULTIPLIER`, to the Cataclysm-DDA C++17 game engine so that relics, mutations, bionics, and worn items can scale the practical skill experience a character earns from hands-on practice. The target consumers are content authors and modders, who gain a JSON-addressable training-speed lever, and players, who experience faster or slower skill growth from enchanted sources. The technical scope is deliberately minimal and point-precise: one enum member, one string-table case, one statement inside `Character::practice`, and one Catch2 test — with a mandated bit-for-bit-unchanged default when no enchantment is present.

### 1.2 Completion Status

```mermaid
%%{init: {'theme':'base','themeVariables':{'pie1':'#5B39F3','pie2':'#FFFFFF','pieStrokeColor':'#B23AF2','pieStrokeWidth':'2px','pieOuterStrokeColor':'#B23AF2','pieSectionTextColor':'#FFFFFF','pieTitleTextSize':'17px','pieLegendTextColor':'#B23AF2'}}}%%
pie title 88.5 Percent Complete — AAP-Scoped Hours
    "Completed Work 92.0h" : 92
    "Remaining Work 12.0h" : 12
```

| Metric | Value |
|---|---|
| **Total Hours** | **104.0 h** |
| **Completed Hours (AI + Manual)** | **92.0 h** (AI 92.0 h · Manual 0.0 h) |
| **Remaining Hours** | **12.0 h** |
| **Percent Complete** | **88.5 %** |

**Calculation (PA1, AAP-scoped work only):**
`Completed 92.0 ÷ (Completed 92.0 + Remaining 12.0) × 100 = 92.0 ÷ 104.0 × 100 = 88.5 %`

**Scope basis.** The denominator contains only (a) deliverables explicitly defined in the Agent Action Plan — requirements R1–R5 and validation criteria VC-1…VC-11 — and (b) the standard path-to-production activities needed to ship them. **All 24 autonomous work items are complete; the entire 12.0 h remainder is human-owned path-to-production work.** Zero AAP rework hours are carried, because every gate passed. Manual hours are 0.0 because all seven commits on this branch are authored by `agent@blitzy.com` — no human engineering time has been spent yet.

### 1.3 Key Accomplishments

- ✅ **R1 — Channel declared.** `SKILL_TRAINING_MULTIPLIER` added to `enum class mod` at `src/magic_enchantment.h:156`, **before** the `NUM_MOD` sentinel, so `enum_traits<enchant_vals::mod>::last` extends over it with no edit to the traits specialization.
- ✅ **R2 — JSON token bound both directions.** `case … SKILL_TRAINING_MULTIPLIER: return "SKILL_TRAINING_MULTIPLIER";` added at `src/magic_enchantment.cpp:181` (98 chars, inside the `*INDENT-OFF*` region). Coupling proved by counter-example: deleting the case fails the build with `error: enumeration value 'SKILL_TRAINING_MULTIPLIER' not handled in switch [-Werror=switch]`.
- ✅ **R3 — Modifier applied at exactly the mandated seam.** Two lines at `src/character.cpp:2551-2552`, immediately after the focus-adjusted `amount` and before `SkillLevel::train`, mirroring the in-function `COMBAT_CATCHUP` precedent — and deliberately upstream of both `amount > 0` guards, so a hostile `multiply ≤ −1.0` can never reach `train()`.
- ✅ **R4 — Deterministic Catch2 test delivered.** `tests/enchantment_skill_training_test.cpp` (132 lines) registers `Enchantment_SKILL_TRAINING_MULTIPLIER_test` under `[magic][enchantments][skill]`, auto-globbed into `cata_test` by all three build systems with **zero build-file edits**.
- ✅ **R5 — Identity default proven, not merely asserted.** No code was written for it; it is a structural property of `modify_value` plus the absent-key-zero accessors. Proved by A/B experiment: with the two seam lines removed, the baseline measurement is still exactly 1000.
- ✅ **Measured ledger matches the AAP table exactly** — baseline 1000 → doubled 2000 → restored 1000, with knowledge-XP parity, plus `multiply −1.0` ⇒ 0 and `multiply −2.0` ⇒ 0.
- ✅ **38,208,297 assertions across 1,846 test cases pass, 0 failed**, with counts bit-identical across three separate full-suite executions.
- ✅ **709-translation-unit from-scratch build with zero warnings and zero errors** under `-Werror -Wall -Wextra`, plus clang-19 / clang-20 parity on the in-scope translation units.
- ✅ **Every runnable CI gate green at full parity** — astyle, clang-tidy (with the repository's own `libCataAnalyzerPlugin.so` under `WarningsAsErrors: '*'`), IWYU (via the repository's own `ci-iwyu-run.py`), JSON, linter, flake8, cmake-format, and translation/spell-check — with **zero NOLINT, pragma, or suppression added anywhere**.
- ✅ **Runtime proven end-to-end through the production JSON path**, including a negative control: an unknown token hard-fails with `Invalid enum string`, so the positive result cannot be a silent no-op.
- ✅ **Diff budget honoured exactly** — 3 files updated (+1, +1, +2) and 1 file created; `doc/`, `data/`, all build files, all CI files, and `src/activity_actor.cpp` show **0 changed lines**.

### 1.4 Critical Unresolved Issues

**There are no unresolved issues inside the AAP scope.** No compilation error, no failing in-scope test, no missing functionality, and no incomplete implementation exists. The rows below are the open decisions and environmental limits that a human must close — each was deliberately left open by the AAP or is provably independent of this change.

| Issue | Impact | Owner | ETA |
|---|---|---|---|
| `doc/JSON/MAGIC.md` `### ID values` table has no row for the new value (0 occurrences under `doc/`) | Modders cannot discover the channel from documentation. Not a code defect; no CI gate validates this table. Deliberate AAP deferral under the MINIMAL CHANGE CLAUSE | Reviewer / Docs | 1.0 h — with review |
| NPC-taught practical XP inherits the multiplier via `who.practice(...)` at `src/activity_actor.cpp:12463` | AAP listed NPC teaching as out of scope, yet it reaches the feature through the AAP's own mandated seam. Excluding it needs a `Character::practice` signature change + an `activity_actor.cpp` edit — both barred by VC-11 | Reviewer / Design | 1.0 h — with review |
| TILES/SDL3, MSVC, and emscripten configurations were never compiled | Container has `libsdl3-dev 3.2.20` but `CMakeLists.txt:294` requires `SDL3 ≥ 3.4.0`; `emcc` absent; no Windows toolchain. Change is frontend-agnostic (no UI code touched) and CURSES was fully validated | Platform Eng. | 3.0 h |
| Pre-existing: `./cataclysm --check-mods` never terminates | An operator using that flag hangs. Root-caused: `main.cpp:778` takes `else if( cli.check_mods )`, skipping `catacurses::init_interface()`; `main.cpp:787` `game_ui::init_ui()` → `ensure_term_size()` then spins. Reproduced identically with an untouched upstream mod ⇒ **independent of this change** | Upstream | Out of scope |
| Pre-existing: 2 hidden `[.]` tests fail (`crafting_test.cpp:433`, `npc_test.cpp:189/191`) | Fail identically on a feature-less binary (same lines, same expansions, same tallies) and are excluded by the project's own CI filter `~[.]` ⇒ **independent of this change** | Upstream | Out of scope |
| Pre-existing: PCH collapses `-MMD`, so `obj/*.d` lists no project headers (0 of 447 match) | Incremental builds after a header edit can leave mixed-vintage objects. Worked around with a mandatory `make clean`; documented in §9 | Upstream | Out of scope |

### 1.5 Access Issues

Validated against this container's actual permissions and package availability during assessment.

| System / Resource | Type of Access | Issue Description | Resolution Status | Owner |
|---|---|---|---|---|
| Git repository `blitzy-research/Cataclysm-DDA` | Read + write (push) | **None.** Token-authenticated remote confirmed via `git remote -v`; write access proved by 7 landed commits | ✅ No issue | — |
| SDL3 development libraries | OS package (apt) | `CMakeLists.txt:292-294` requires `find_package(SDL3 3.4.0 CONFIG)` for `SDL_SetGPURenderState`/`SDL_GetGPURendererDevice`; the only apt candidate is **`libsdl3-dev 3.2.20+ds-2`** ⇒ TILES frontend cannot be built here | ⚠ Open — CURSES (Makefile default, and upstream CI's "GCC 14, Ubuntu, Curses" job) built and validated instead | Platform Eng. |
| Emscripten SDK (`emcc`) | Toolchain | Not installed and no emsdk present ⇒ the WebAssembly/browser target cannot be produced. Confirmed at runtime: the web shell's `cataclysm-tiles.js` and `cataclysm-tiles.data.js` both 404 (see §4) | ⚠ Open — relies on the `emscripten.yml` CI job | Platform Eng. |
| Windows / MSVC and macOS / XCode toolchains | Toolchain | Not present in a Linux container ⇒ `msvc-full-features.yml`, CodeQL, and Android jobs are not runnable locally. Mitigated by the vcxproj `..\tests\*.cpp` glob (no project-file edit needed) and by the clang-tidy suite covering static analysis | ⚠ Open — relies on upstream CI | Platform Eng. |
| GitHub Actions (35 workflows) | CI execution | Cannot be triggered without an open pull request; every runnable gate was reproduced locally at CI parity instead | ⚠ Open — resolves on PR creation | Submitter |
| Service credentials / API keys / database / message queue | — | **None required.** The project has no package manifests to install, no network I/O, no datastore, and no external service dependency; the feature adds none | ✅ No issue | — |

### 1.6 Recommended Next Steps

1. **[High]** Review the 4-file diff (`git diff f38c2fbae3..3e48b96a0c`) — verify the enum member sits before `NUM_MOD`, the string literal is character-identical and unique, the seam sits upstream of both `amount > 0` guards, and the test restores the shared avatar cache. **2.0 h**
2. **[High]** Open the upstream pull request using the description in this guide verbatim — `.github/workflows/pr-validator.yml:15` requires a `#### Summary` line followed by a quoted `Features "…"` category — then drive all 35 workflows green. Note that `check-branch-name.yml` may object to the `blitzy-…` branch name. **3.0 h**
3. **[Medium]** Build and smoke-test the three configurations unavailable here — TILES with SDL3 ≥ 3.4.0, the MSVC solution, and emscripten — confirming the new test compiles in and passes wherever a test binary exists. **3.0 h**
4. **[Medium]** Close the two AAP-flagged reviewer-overridable decisions: whether to add the one-line `doc/JSON/MAGIC.md` row (exact slot recorded in §10 C) and whether NPC-taught XP should inherit the multiplier. **2.0 h combined**
5. **[Medium]** Obtain game-design sign-off on the channel semantics — `(amount + add) × (1 + multiply)`, `multiply: 1.0` ⇒ exactly double, absent enchantment ⇒ bit-for-bit unchanged — noting that theory/knowledge XP consumes the same scaled `amount` by construction. **1.0 h**

---

## 2. Project Hours Breakdown

### 2.1 Completed Work Detail

Every component traces to a specific AAP requirement (R#), validation criterion (VC-#), or AAP enterprise-standard commitment (ESP-#).

| Component | Hours | Description |
|---|---|---|
| [R1+R2] Enchantment channel declaration + JSON token binding | 2.0 | Enum member inserted before `NUM_MOD` at `src/magic_enchantment.h:156`; matching unique `enum_to_string` case at `src/magic_enchantment.cpp:181`; verified `enum_traits` needs no edit and the literal collides with nothing across the ~120-case switch |
| [R3] Practice-seam modifier application | 2.5 | Located the exact seam in an 8,390-line translation unit; wrapped the call to satisfy `--max-code-length=100` using the house continuation-indent rule; matched the `COMBAT_CATCHUP` precedent; confirmed no cast, no null check, and no new include are required |
| [R4] Catch2 verification test | 12.0 | 132-line deterministic integration test across 5 hardening commits: derived the 1000/2000/1000 ledger from the focus model and option defaults, discovered the focus-drain re-pinning requirement, used raw `exercise(true)`, granted via the production `enchantment::load` parser, added `on_out_of_scope` cache restoration, and extended coverage to negative multipliers and an invalid token |
| [R5] Identity-default verification (zero-code) | 1.0 | Established that identity emerges from `modify_value` + absent-key-zero accessors rather than a branch; asserted on both XP observables |
| [AAP 0.2/0.3] Repository scope discovery and integration analysis | 6.0 | Negative proof that only 4 files change (sentinel has 3 occurrences repo-wide; enum never enumerated generically; `COMBAT_CATCHUP` analogue resolves to the same file set); 72-call-site / 20-TU ripple analysis; end-to-end save-format neutrality proof |
| Security review pass and closure | 2.0 | Extreme-value and hostile-multiplier analysis; confirmed the pre-seam `std::min(1000, amount)` clamp and the downstream positive-amount guards bound the blast radius; findings closed in commit `a0a3cc3ff4` |
| [VC-1] From-scratch build validation | 8.0 | `make clean` + `CCACHE=0` build of **709 TUs** (458 engine + 249 test), exit 0, **zero** diagnostics under `-Werror -Wall -Wextra`; isolated the PCH `-MMD` degeneracy with controlled probes; `-Wswitch` counter-example; clang++-19 and clang++-20 parity via CMake |
| [VC-2 + VC-4] Feature test execution and A/B causality proof | 5.0 | Ran the new test; then compiled a copy of `character.cpp` with **only** the 2 seam lines removed, relinked, and re-ran — the test correctly failed at `:88` (`1000 == 2000`) while the baseline stayed 1000, proving both causality and bit-for-bit identity; restored and `cmp`-verified the object byte-identical |
| [VC-3] Full-suite regression validation | 10.0 | 38,208,297 assertions / 1,846 cases across the repository's own 3 CI batches; `make check` independently; three separate full-suite runs producing bit-identical counts; all 64 hidden `[.]` tests enumerated and the seam-adjacent subset executed |
| [VC-5] Formatting gate | 0.5 | `make astyle-check` → "no astyle regressions"; per-file `--dry-run` `Unchanged` ×4; line-length audit of all 136 added lines (max 98 / 100) |
| [VC-6a] clang-tidy at full CI parity | 5.0 | Built the repository's own `libCataAnalyzerPlugin.so`, ran `build-scripts/clang-tidy-wrapper.sh` with `LD_PRELOAD` active under `WarningsAsErrors: '*'` — exit 0, zero user-code diagnostics; diagnosed a stale CMake cache that had silently disabled the plugin |
| [VC-6b] IWYU at full CI parity | 5.0 | Ran the repository's own `build-scripts/ci-iwyu-run.py` (IWYU 0.23 / clang-19, `make includes` graph, `cata.imp`, `--cxx17ns`); all 4 in-scope files clean; A/B against a pre-feature tree produced a byte-identical 29-file upstream suggestion set; shimmed Debian's differing IWYU binary names so the CI script ran unmodified |
| [VC-6c] IWYU staleness remediation | 4.0 | The gate's `fix_include` had rewritten 29 upstream files; restored all 29, rebuilt the 5 src + 36 test TUs it invalidated, re-linked, and **re-ran the entire 38.2 M-assertion suite** on the resulting binaries |
| [VC-7] JSON gates | 1.0 | `chkjson` exit 0; `validate_json.py` all files healthy; `make style-json` reformat-free; confirmed `doc/` and `data/` diffs are empty so `json.yml` is a genuine no-op |
| [VC-8] Save-format neutrality verification | 1.0 | Traced write (`enchant_cache::serialize` → `io::enum_to_string`) and read (`enchant_cache::load` → `io::string_to_enum`) paths; confirmed **no** `enchant_cache::deserialize` exists anywhere; `savegame_version` stays 39; character saves rebuild rather than persist the cache |
| [VC-9] Runtime JSON-contract proof | 4.0 | Authored a throwaway game-data mod carrying the user's exact contract plus a harder `{"add":250,"multiply":0.5}` variant — loaded clean with zero `debugmsg`; the same mod with `SKILL_TRAINING_MULTIPLIER_BOGUS` hard-failed (`Invalid enum string`, exit 255); corrected the record that `--jsonverify` is shallow in this build |
| [VC-10] PR metadata validation | 0.5 | Validated the `pr-validator.yml` description regex with positive and negative controls and produced a compliant PR body |
| [VC-11] Diff-budget audit | 0.5 | Confirmed exactly 3 UPDATE (+1/+1/+2) and 1 CREATE, +136 / −0, with zero out-of-scope files and both AAP deferrals untouched |
| [ESP-2] Non-VC CI workflow parity + gate tooling provisioning | 8.0 | `linter.yml` exact parity (`make -k astyle-fast style-all-json-parallel` then `git diff --quiet`, both exit 0, in-place astyle over ~1,300 sources changed nothing); `make python-check` flake8 0; `cmakelang.lint` over the workflow's 8-file list clean; `text-changes-analyzer` (`update_pot.sh` on both trees, 132,888 identical msgids, `pot_diff.py` → empty, spell check 0); provisioned flake8 / cmakelang / polib / pyspellchecker out-of-repo |
| Runtime validation (terminal + curses UI) | 4.0 | `--version` / `--help` / `chkjson` / `zzip` smoke tests; built a PTY harness and drove the real curses UI at 120×45 through the language selector, full main menu, and New Game submenu with a clean exit and zero `debug.log` errors |
| Environment and dependency verification | 2.0 | Verified all 5 dependency modules with no package manifests to install; both build systems resolve; CMake independently proved the new test is auto-globbed into `cata_test` |
| Validation-process defect remediation + workspace restoration | 4.0 | Neutralised 7 process defects (PCH `-MMD`, IWYU write-back, non-side-effect-free `make -n`, IWYU binary naming, 300 s inactivity SIGINT, stale CMake cache, mod path resolution) and removed every scratch artifact, leaving the tree pristine |
| Out-of-scope finding investigation | 4.0 | Root-caused and control-tested OOS-1…OOS-5, proving each independent of this change rather than dismissing them |
| **Total Completed** | **92.0** | Matches Completed Hours in §1.2 |

### 2.2 Remaining Work Detail

| Category | Hours | Priority |
|---|---|---|
| [Path-to-production] Maintainer code review of the 4-file / +136-line diff | 2.0 | High |
| [Path-to-production] Upstream PR submission with a `pr-validator`-compliant body; drive all 35 GitHub workflows green | 3.0 | High |
| [Path-to-production] Verify the three configurations unbuildable in this container — TILES/SDL3 ≥ 3.4.0, MSVC solution, emscripten | 3.0 | Medium |
| [AAP deferral] Reviewer decision on the `doc/JSON/MAGIC.md` ID-table row (one-line insert at the recorded slot) | 1.0 | Medium |
| [AAP deferral] Reviewer decision on NPC-teaching inheritance (`src/activity_actor.cpp:12463`) | 1.0 | Medium |
| [Path-to-production] Game-design / balance sign-off on channel semantics and the identity default | 1.0 | Medium |
| [Path-to-production] Merge and post-merge monitoring (changelog / label workflows, downstream reports) | 1.0 | Low |
| **Total Remaining** | **12.0** | High 5.0 · Medium 6.0 · Low 1.0 |

### 2.3 Reconciliation

| Check | Result |
|---|---|
| §2.1 total | 92.0 h |
| §2.2 total | 12.0 h |
| §2.1 + §2.2 | 104.0 h = **Total Hours in §1.2** ✅ |
| §2.2 total vs §1.2 Remaining vs §7 pie "Remaining Work" | 12.0 = 12.0 = 12.0 ✅ |
| Completion | 92.0 ÷ 104.0 = **88.5 %** — identical in §1.2, §7, and §8 ✅ |
| AAP items delivered | 24 of 24 autonomous items (R1–R5, VC-1…VC-11, ESP-driven gate parity, runtime, environment, remediation, OOS triage) |
| Confidence | Completed hours **High** (independently re-verified or backed by executed logs); remaining hours **Medium-High** (human review latency and CI queue are estimates) |

**Deliberately excluded from both totals** (outside AAP scope + path to production, and stated here so the numbers are auditable): authoring game content or mod JSON that uses the channel — AAP §0.5.2 forbids balance-affecting content in this change and it is not required to ship the engine channel; fixing the pre-existing `--check-mods` hang; fixing the two pre-existing hidden `[.]` failures; patching the PCH `-MMD` Makefile defect; acting on the 29 environmental upstream IWYU suggestions.

---

## 3. Test Results

All rows below originate from Blitzy's own autonomous validation executions on this branch's shipped binaries. Rows marked **↻** were **independently re-executed during this assessment** and reproduced identically.

| Test Category | Framework | Total Tests | Passed | Failed | Coverage % | Notes |
|---|---|---|---|---|---|---|
| Feature integration — `Enchantment_SKILL_TRAINING_MULTIPLIER_test` ↻ | Catch2 v2.13.10 | 1 case / 22 assertions | 22 | 0 | 4 of 4 in-scope files exercised | Ledger baseline 1000 → doubled 2000 → restored 1000; knowledge-XP parity; `multiply −1.0` ⇒ 0; `multiply −2.0` ⇒ 0; `CHECK_THROWS` on an unknown token |
| Adjacent-surface regression — `[enchantments],[magic],[skill]` ↻ | Catch2 v2.13.10 | 32 cases / 12,466 assertions | 12,466 | 0 | 3 tag families, 100 % of registered cases | Enchantment, magic, and skill subsystems — the surfaces most exposed to the new enum member |
| Test-name conformance — `enforce_normalized_test_cases` ↻ | Catch2 v2.13.10 | 1 case / 1,910 assertions | 1,910 | 0 | 100 % of registered test names | Validates the new underscore-delimited case name against the `[a-zA-Z0-9_+/-]` whitelist |
| CI batch 1 — `crafting_skill_gain` | Catch2 v2.13.10 | 1 case / 11,858 assertions | 11,858 | 0 | Crafting XP path | Highest-traffic consumer of `Character::practice` |
| CI batch 2 — `[slow] ~crafting_skill_gain` | Catch2 v2.13.10 | 16 cases / 9,207,719 assertions | 9,207,719 | 0 | Slow/statistical suite | Balance and long-horizon simulations |
| CI batch 3 — `~[slow] ~[.]` | Catch2 v2.13.10 | 1,829 cases / 28,988,720 assertions | 28,988,720 | 0 | Full fast suite | The project's own default CI shard |
| **Full-suite total** (batches 1–3; the repository's own `tests/Makefile:76` batching) | Catch2 v2.13.10 | **1,846 cases / 38,208,297 assertions** | **38,208,297** | **0** | 1,846 of 1,846 registered cases = **100 %** | Counts bit-identical across three separate executions ⇒ deterministic. `make check` also passed independently with a time-based seed |
| Hidden `[.]` seam-adjacent subset | Catch2 v2.13.10 | 6 cases / 64,650 assertions | 64,650 | 0 | `[zzip]` 118, `synthetic_recipe_fail_chances` 64,520, `on_load-similar-to-per-turn` 12 | All 64 hidden tests enumerated; the seam-relevant subset executed and green |
| Causality control (A/B, deliberate negative test) | Catch2 v2.13.10 | 1 case | 0 | 1 *(expected)* | Feature-less control binary | With **only** the 2 seam lines removed the test correctly FAILED at `:88` (`1000 == 2000`) while the baseline stayed 1000 — proves the test measures the feature and proves R5 identity against code lacking it |
| Build-gate control (`-Wswitch`, deliberate negative test) | GCC 14.3.0 `-Werror` | 1 compile | 0 | 1 *(expected)* | Header ↔ string-table coupling | Deleting the `enum_to_string` case yields `error: enumeration value 'SKILL_TRAINING_MULTIPLIER' not handled in switch [-Werror=switch]` |
| Runtime JSON contract + negative control | Native binary / game-data loader | 2 loads | 1 positive | 1 *(expected reject)* | Production mod-load path | User's exact contract loaded clean, zero `debugmsg`; `…_BOGUS` token → `Invalid enum string`, exit 255 |
| Static analysis — clang-tidy (CI parity) | clang-tidy + repo `CataAnalyzerPlugin` | 4 files | 4 | 0 | 100 % of in-scope files | `WarningsAsErrors: '*'`, `LD_PRELOAD` active; zero suppressions added |
| Include hygiene — IWYU (CI parity) | IWYU 0.23 / clang-19 | 4 files | 4 | 0 | 100 % of in-scope files | Via the repository's own `ci-iwyu-run.py`; A/B baseline byte-identical |
| Formatting — astyle ↻ | astyle 3.1 + `.astylerc` | 4 files | 4 | 0 | 100 % of in-scope files | `make astyle-check` → "no astyle regressions"; max added line 98 / 100 |
| JSON integrity ↻ | `chkjson` + `validate_json.py` + `style-json` | 6,571 files | 6,571 | 0 | 100 % of data JSON | "All 6571 JSON files healthy." (the validator's earlier run counted 6,574 while its throwaway probe mod was present) |
| Python / CMake / translation gates | flake8 7.1.0 · cmakelang 0.6.13 · gettext 0.23.1 | 3 gate suites | 3 | 0 | Repo Python, 8 CMake files, 132,888 msgids | flake8 0; cmakelang 0; `pot_diff.py` → `{"deleted": [], "added": []}`; spell check exit 0 |

**Coverage instrumentation note (honesty statement).** This repository has **no** line-coverage tooling — a search for `gcov`, `lcov`, `--coverage`, `codecov`, and `coveralls` across `Makefile`, `CMakeLists.txt`, and all 35 workflows returns nothing. The Coverage % column therefore reports *scope* coverage (in-scope files exercised, registered cases executed, files gated) rather than an unavailable line-coverage percentage. No coverage number has been invented.

---

## 4. Runtime Validation & UI Verification

### 4.1 Native binary and engine health

- ✅ **Operational** — `./cataclysm --version` → exit 0, `Cataclysm Dark Days Ahead: 3e48b96a0c`, `-tiles, -sound`, `data dir: data/`, `user dir: ./` *(re-executed during this assessment)*
- ✅ **Operational** — `./cataclysm --help` → exit 0, full CLI reference printed *(re-executed)*
- ✅ **Operational** — `./chkjson` → exit 0 *(re-executed)*; `./zzip` → OK
- ✅ **Operational** — full core + mods data load through the `cata_test` harness: "Dark Days Ahead pack load time:: 1,949,662 us", "TESTING DATA pack load time:: 67,339 us", "Game data loaded", **zero errors** — and the harness fails the run on *any* logged error (`tests/test_main.cpp:523-532`), so a clean run is itself an assertion
- ⚠ **Partial** — `./cataclysm --check-mods` never terminates. **Pre-existing and independent**: root-caused to `main.cpp:778` taking `else if( cli.check_mods )` and skipping `catacurses::init_interface()`, after which `main.cpp:787` `game_ui::init_ui()` → `ensure_term_size()` loops with curses uninitialised; an untouched upstream mod hangs identically
- ⚠ **Partial** — `--jsonverify` is a *shallow* check in this build (`main.cpp:794` → `game::load_static_data()`), so full-data evidence comes from `chkjson` and the `cata_test` load path instead. Recorded for accuracy rather than glossed over

### 4.2 Curses UI verification (the project's primary validated frontend)

- ✅ **Operational** — driven under a **real PTY** at `TERM=xterm-256color`, 120×45: language selector, then the full main menu (MOTD, New Game, Load, World, Settings, Help, Credits, Quit), then the New Game submenu (Custom Character / Preset / Random / Play Now / Default Scenario) plus "Tip of the day"
- ✅ **Operational** — clean exit; **zero** `debug.log` errors across the session

### 4.3 Feature verification through the production data path

- ✅ **Operational** — a game-data mod carrying the user's exact contract `{"value":"SKILL_TRAINING_MULTIPLIER","multiply":1.0}` plus a harder `{"add":250,"multiply":0.5}` variant loaded cleanly: "Blitzy Runtime Probe pack load time:: 316us", "Game data loaded", exit 0, **zero `debugmsg`**
- ✅ **Operational (negative control)** — the identical mod with token `SKILL_TRAINING_MULTIPLIER_BOGUS` hard-failed: "Fail to initialize global game state", `Invalid enum string 'SKILL_TRAINING_MULTIPLIER_BOGUS' for 'enchant_vals::mod'`, exit 255. This proves name-based resolution at load time **and** that the positive result cannot be a silent no-op — satisfying VC-9 at runtime, not merely in unit tests

### 4.4 Web / browser UI verification — no web surface exists to validate

Cataclysm-DDA's shipped frontends are terminal/ncurses and SDL desktop; it additionally has an optional Emscripten/WebAssembly target whose HTML shell is `build-data/web/index.html`. Rather than assume that surface is irrelevant, it was **empirically tested**: the shell was served over a local static HTTP server and loaded in a real headless Chrome.

- ❌ **Failing (expected, and documented as such)** — the page renders only a static shell: title `Cataclysm: Dark Days Ahead`, a solid-black canvas, and a frozen `Downloading...` overlay. **No interactive game UI boots.**
- **Root cause, isolated:** the two Emscripten artifacts the shell loads — `cataclysm-tiles.js` and `cataclysm-tiles.data.js` — both return **HTTP 404** (`net::ERR_ABORTED`), because `emcc` is absent so the WebAssembly build was never produced. Corroborated three ways: Chrome DevTools network log, out-of-band `curl`, and the HTTP server's own access log.
- **Boot oracle (the application's own definition):** the shell hides its overlay only on the `menuready` event, dispatched exclusively by the compiled module. `DOMContentLoaded` fired at 22 ms and `load` at 30 ms; **`menuready` never fired**, and the overlay stayed `display: block` across a full 30-second settle.
- **Corroborating instrumentation:** `Object.keys(Module)` contains only the 6 keys the inline HTML stub defines — `calledRun`, `asm`, `FS` and every Emscripten-injected key are `undefined`; the canvas backing store is the untouched HTML default 300×150 with **0 non-zero pixels** and a `toDataURL()` byte-identical to a blank canvas; no `.wasm` request was ever issued. Keyboard input (Enter, Escape, `n`, ArrowDown, `?`) reached the focused canvas (`document.activeElement === CANVAS#canvas`) and produced no response — input plumbing is fine, there is simply no game behind it.
- **Notable correction:** the failure is **not** caused by network restrictions. All four cdnjs resources returned HTTP 200 and executed with valid SRI hashes (`screenfull.isEnabled === true`, `JSZip.version === "3.10.1"`). The missing `emcc` output is the single isolated cause.
- **Conclusion for this project:** ✅ no browser-reachable route exists through which the `SKILL_TRAINING_MULTIPLIER` change could be exercised, so native `cata_test` verification — exactly what AAP §0.4.3 prescribes — is the correct and complete validation path. Verifying the emscripten configuration is tracked as remaining work in §2.2.

**Evidence artifacts** (untracked; produced during this assessment, not part of the committed diff):

| Artifact | Path |
|---|---|
| Web shell after 30 s settle | `blitzy/screenshots/cdda-web-shell-load.png` |
| Shell settings menu open | `blitzy/screenshots/cdda-web-shell-settings-menu-open.png` |
| Boot-attempt recording | `blitzy/screen_recordings/cdda_web_shell_boot_attempt.webm` |
| Interactivity-probe recording | `blitzy/screen_recordings/cdda_web_shell_interactivity_probe.webm` |

---

## 5. Compliance & Quality Review

### 5.1 AAP requirement compliance matrix

| AAP Deliverable | Benchmark | Status | Progress | Evidence |
|---|---|---|---|---|
| **R1** Enum member before `NUM_MOD` | Enum extends `enum_traits::last` without editing it | ✅ Pass | 100 % | `src/magic_enchantment.h:156`; traits at `:448-451` untouched |
| **R2** `enum_to_string` case, token exact and unique | Builds under `-Wswitch`; no lookup-map collision | ✅ Pass | 100 % | `src/magic_enchantment.cpp:181`; 98 chars; counter-example build failure captured |
| **R3** Modifier applied at the mandated seam | After focus-adjusted `amount`, before `SkillLevel::train` | ✅ Pass | 100 % | `src/character.cpp:2551-2552`, upstream of the `:2563` and `:2572` guards |
| **R4** Catch2 test in `cata_test` | Correct name/tags; no build-file edit | ✅ Pass | 100 % | 132-line test; 22 assertions pass; auto-globbed by all 3 build systems |
| **R5** Identity default when absent | Bit-for-bit unchanged training | ✅ Pass | 100 % | Structural (absent-key-zero accessors) + A/B against a feature-less binary |
| **VC-1** Clean build `-Werror -Wall -Wextra` | Zero new diagnostics | ✅ Pass | 100 % | 709 TUs from scratch, exit 0, zero warnings; clang-19/20 parity |
| **VC-2** New test passes with the exact ledger | 1000 / 2000 / 1000 | ✅ Pass | 100 % | Re-executed during this assessment: 22 assertions, exit 0 |
| **VC-3** No regression on the adjacent surface | `[skill]`, `[enchantments]`, `[magic]`, focus, name gate, `make check` | ✅ Pass | 100 % | 38,208,297 assertions / 1,846 cases, 0 failed; three sub-suites re-executed here |
| **VC-4** Identity preserved bit-for-bit | Pre-change training rate | ✅ Pass | 100 % | Baseline 1000 on both the feature and no-seam binaries |
| **VC-5** Formatting gate | `make astyle-check` reports no change | ✅ Pass | 100 % | "no astyle regressions" (re-executed); `Unchanged` ×4 |
| **VC-6** clang-tidy + IWYU, **no suppression** | `WarningsAsErrors: '*'`; IWYU clean | ✅ Pass | 100 % | Full CI parity with the repo's own plugin and `ci-iwyu-run.py`; **0** NOLINT/pragma in the diff |
| **VC-7** JSON gate is a no-op | No JSON file edited | ✅ Pass | 100 % | `doc/` and `data/` diffs empty; `chkjson` 0; 6,571 files healthy |
| **VC-8** Existing saves load unchanged | No ordinal on disk; version 39 | ✅ Pass | 100 % | Name-based serialize/load only; no `deserialize` symbol exists; `src/savegame.cpp:82` unchanged |
| **VC-9** User's exact JSON loads without error | No exception, no `debugmsg` | ✅ Pass | 100 % | Runtime mod probe clean + `…_BOGUS` negative control rejected |
| **VC-10** PR metadata valid | `pr-validator.yml:15` regex | ✅ Pass | 100 % | Regex validated with +/− controls; compliant body supplied with this guide |
| **VC-11** Diff budget respected | 3 UPDATE (+1/+1/+2) + 1 CREATE | ✅ Pass | 100 % | 4 files, +136 / −0; zero out-of-scope files |

### 5.2 Repository quality-gate matrix

| Gate / Workflow | Benchmark | Status | Notes |
|---|---|---|---|
| `astyle.yml` → `make astyle-check` | Zero reformat | ✅ Pass | Re-executed here: "no astyle regressions" |
| `clang-tidy.yml` | `WarningsAsErrors: '*'` | ✅ Pass | Full parity with the repo's own `libCataAnalyzerPlugin.so` under `LD_PRELOAD` |
| `iwyu.yml` | Include-what-you-use clean | ✅ Pass | Repo's own `ci-iwyu-run.py`; A/B baseline byte-identical |
| `linter.yml` | `astyle-fast` + `style-all-json-parallel` leave the tree unchanged | ✅ Pass | Both `git diff --quiet` checks exit 0 over ~1,300 sources |
| `json.yml` | JSON valid and style-clean | ✅ Pass | No JSON edited; `chkjson` 0; 6,571 healthy; `style-json` reformat-free |
| `flake8.yml` → `make python-check` | Zero findings | ✅ Pass | flake8 7.1.0, exit 0 |
| `cmake-format.yml` | cmakelang clean | ✅ Pass | 8-file workflow list, zero lint |
| `text-changes-analyzer.yml` | No unintended msgid churn | ✅ Pass | 132,888 identical msgids; `pot_diff.py` → empty; spell check 0 |
| `pr-validator.yml` | `#### Summary` regex | ✅ Pass | Validated with positive and negative controls |
| C++17 standard conformance | `-std=c++17` | ✅ Pass | `Makefile:533`, `CMakeLists.txt:270-272` |
| Zero-placeholder policy | No TODO/FIXME/stub/dead code | ✅ Pass | Diff grep for `NOLINT`/`TODO`/`FIXME`/`XXX`/`HACK`/`pragma`/placeholder returns nothing |
| Commit authorship | `Blitzy Agent <agent@blitzy.com>` | ✅ Pass | 7 of 7 commits |
| `matrix.yml`, `msvc-full-features.yml`, `emscripten.yml`, `codeql-analysis.yml` | Multi-platform build | ⚠ Deferred | Not runnable in this Linux container (SDL3 3.2.20 < 3.4.0; no `emcc`; no Windows/macOS toolchain). Tracked in §2.2 |

### 5.3 Fixes applied during autonomous validation

No code defect was found in the in-scope files — the implementation was verified correct character-for-character against AAP §0.4.2 rather than trusted. The corrections applied were to the *validation apparatus*: (1) forced a full `make clean` + `CCACHE=0` rebuild after proving PCH collapses `-MMD` dependency output, so no stale object could mask an ODR/bounds hazard from inserting before the sentinel; (2) restored 29 upstream files that the IWYU gate's `fix_include` had rewritten, rebuilt the 41 invalidated TUs, re-linked, and re-ran the entire 38.2 M-assertion suite; (3) replaced dry-run probing with a side-effect-free mtime audit after discovering `make -n` links via a `+`-prefixed recipe; (4) shimmed Debian's IWYU binary names so the repository's own CI script ran unmodified; (5) re-executed long suites detached after a shell inactivity timeout masqueraded as a SIGINT failure; (6) reconfigured a stale CMake cache that had silently disabled the clang-tidy plugin; (7) relocated the runtime probe mod after establishing that mods resolve under the user directory rather than the working directory. Every scratch artifact was then removed and the tree left pristine.

### 5.4 Outstanding compliance items

| Item | Nature | Disposition |
|---|---|---|
| `doc/JSON/MAGIC.md` ID-table row | Repository convention, **not** a CI gate | Deliberate AAP deferral; exact insertion slot recorded in §10 C; reviewer-overridable |
| NPC-teaching inheritance | AAP-flagged behavioural consequence | Accepted and surfaced; excluding it would breach the diff budget |
| Multi-platform CI configurations | Environmental | Deferred to upstream CI; the change touches no frontend code |

---

## 6. Risk Assessment

| Risk | Category | Severity | Probability | Mitigation | Status |
|---|---|---|---|---|---|
| NPC-taught practical XP inherits the multiplier (`src/activity_actor.cpp:12463`) | Technical / Design | Low | High | AAP-flagged reviewer-overridable; inert until content grants the channel; excluding it needs a signature change barred by VC-11 | Open — decision |
| Knowledge (theory) XP consumes the already-scaled `amount` (`SkillLevel::train` derives it) | Technical | Low | High | Unavoidable given the AAP-mandated seam; the knowledge formula itself is untouched; asserted in the test (parity + doubling) | Accepted / documented |
| `double` → `int` narrowing at the seam with no cast | Technical | Low | Low | Matches the `get_effective_focus` precedent; `bugprone-narrowing-conversions` disabled in `.clang-tidy`; `-Wconversion`/`-Wfloat-conversion` absent; clang-tidy green at CI parity | Closed |
| Hostile `multiply ≤ −1.0` driving non-positive XP toward `SkillLevel::train` | Technical | Medium | Low | Seam placed upstream of both `amount > 0` guards; test asserts 0 for `−1.0` and `−2.0`; `train()`'s negative-input `debugmsg` never reachable | Closed by design + test |
| PCH collapses `-MMD` ⇒ incremental builds after a header edit can mix object vintages | Technical | Medium | Medium | Mandatory `make clean` after header edits (documented in §9); validator used a full from-scratch build; hazard is real because the member is inserted before the sentinel | Open — pre-existing, out of scope |
| Documentation drift: modders cannot discover the channel | Technical | Low | High | One-line fix with the exact slot recorded; no CI gate validates the table | Open — deliberate deferral |
| Untrusted mod/relic JSON supplying extreme `add`/`multiply` | Security | Low | Low | `std::min(1000, amount)` clamp precedes the seam; positive-amount guards and the grinding cap follow; int-narrowed local with no allocation; security review closed in `a0a3cc3ff4` | Closed |
| Unknown enum token causing a denial-of-load | Security | Low | Low | Pre-existing intended engine behaviour — `enchantment::load` throws (hard signal), `enchant_cache::load` reports via `debugmsg`; proven with the `…_BOGUS` control | Closed |
| New dependency, new I/O, or new serialization attack surface | Security | None | None | Zero manifest change, zero new `#include`, no network path, save format provably neutral | Closed |
| Findings concealed behind analyzer suppressions | Security | None | None | **Zero** NOLINT / pragma / suppression added anywhere; clang-tidy ran under `WarningsAsErrors: '*'` | Closed |
| TILES / MSVC / emscripten configurations unverified locally | Operational | Medium | Low | Change is frontend-agnostic (no UI code touched); CURSES fully validated and matches upstream CI's Ubuntu-Curses job; vcxproj globs `..\tests\*.cpp` | Open — §2.2 |
| Pre-existing `--check-mods` hang | Operational | Low | Medium | Root-caused with an untouched-mod control proving independence; use `chkjson` + the `cata_test` load path instead | Open — out of scope |
| Two pre-existing hidden `[.]` test failures | Operational | Low | Certain | Identical failures on a feature-less binary; excluded by the project's own `~[.]` CI filter | Open — out of scope |
| Long validation runs tripping a 300 s inactivity timeout and looking like failures | Operational | Low | Medium | Run detached (`setsid nohup`) or use the repository's own 3-batch split; documented in §9 | Closed — procedural |
| Build resource cost (709 TUs, 276 MB + 359 MB binaries, ~2 GB tree) | Operational | Low | High | `ccache` 4.11.2 on by default; `-j$(nproc)`; disk requirement documented in §9 | Closed — informational |
| 72 `practice()` call sites across 20 TUs inherit the multiplier | Integration | Low | High by design | Identity default ⇒ zero behavioural change until content grants the channel; 38.2 M-assertion suite green | Closed / accepted |
| No shipped content uses the channel, so it is inert until adopted | Integration | Low | High | Proven end-to-end through a real game-data mod; documenting the value (deferral) is the discovery path; content authoring is deliberately out of AAP scope | Open — informational |
| Forward compatibility: a new token read by an older binary | Integration | Low | Low | `enchant_cache::load` catches and reports via `debugmsg` rather than crashing — the engine's existing intended behaviour | Closed |
| 29 upstream files draw IWYU suggestions in this environment | Integration | Low | Medium | A/B proved the suggestion set byte-identical before and after the feature; never let `fix_include` write to the tree | Open — environmental |

---

## 7. Visual Project Status

### 7.1 Project hours breakdown

```mermaid
%%{init: {'theme':'base','themeVariables':{'pie1':'#5B39F3','pie2':'#FFFFFF','pieStrokeColor':'#B23AF2','pieStrokeWidth':'2px','pieOuterStrokeColor':'#B23AF2','pieSectionTextColor':'#FFFFFF','pieLegendTextColor':'#B23AF2'}}}%%
pie title Project Hours Breakdown — 104.0h Total
    "Completed Work" : 92
    "Remaining Work" : 12
```

*Completed Work = **92.0 h** (Dark Blue `#5B39F3`) · Remaining Work = **12.0 h** (White `#FFFFFF`) · Total **104.0 h** · **88.5 % complete**.*

### 7.2 Remaining work by priority

```mermaid
%%{init: {'theme':'base','themeVariables':{'pie1':'#5B39F3','pie2':'#A8FDD9','pie3':'#FFFFFF','pieStrokeColor':'#B23AF2','pieStrokeWidth':'2px','pieOuterStrokeColor':'#B23AF2','pieLegendTextColor':'#B23AF2'}}}%%
pie title Remaining 12.0h by Priority
    "High" : 5
    "Medium" : 6
    "Low" : 1
```

### 7.3 Remaining hours per §2.2 category

| Category | Hours | Bar |
|---|---|---|
| Upstream PR + 35-workflow CI | 3.0 | ██████ |
| Cross-platform verification (TILES / MSVC / emscripten) | 3.0 | ██████ |
| Maintainer code review | 2.0 | ████ |
| `doc/JSON/MAGIC.md` deferral decision | 1.0 | ██ |
| NPC-teaching deferral decision | 1.0 | ██ |
| Design / balance sign-off | 1.0 | ██ |
| Merge + post-merge monitoring | 1.0 | ██ |
| **Total** | **12.0** | |

### 7.4 AAP item completion

| Band | Count | Share |
|---|---|---|
| Autonomous items completed (R1–R5, VC-1…VC-11, ESP gate parity, runtime, environment, remediation, OOS triage) | 24 of 24 | 100 % |
| Autonomous items partially completed | 0 | 0 % |
| Autonomous items not started | 0 | 0 % |
| Path-to-production items awaiting a human | 7 | — |

---

## 8. Summary & Recommendations

### 8.1 Achievements

The project stands at **88.5 % complete (92.0 of 104.0 AAP-scoped hours)**. Every autonomous deliverable in the Agent Action Plan is finished: the enchantment channel is declared, its JSON token is bound in both directions, the modifier is applied at precisely the mandated seam, and a 132-line deterministic Catch2 test proves the behaviour. The diff is exactly the declared budget — three files updated by +1, +1, and +2 lines and one file created, +136 / −0 in total — with `doc/`, `data/`, every build file, every CI file, and `src/activity_actor.cpp` showing zero changed lines.

What distinguishes this work is that the central claims were *proved rather than asserted*. Causality was established by A/B experiment: with only the two seam lines removed, the test correctly fails while the baseline stays at exactly 1000, which simultaneously demonstrates that the test measures the feature and that the identity default holds bit-for-bit against code lacking the feature entirely. The header ↔ string-table coupling was demonstrated by counter-example build failure. The JSON contract was exercised through a real game-data mod with a negative control that hard-fails on an unknown token, so the positive result cannot be a silent no-op. Behind those proofs sit 38,208,297 passing assertions across 1,846 test cases with zero failures, counts reproducing bit-identically across three separate executions, a 709-translation-unit from-scratch build with zero diagnostics under `-Werror`, and every runnable CI gate green at full parity — with zero suppressions introduced anywhere.

### 8.2 Remaining gaps

The remaining **12.0 hours** contain **no AAP rework whatsoever** — no failing test, no compilation error, no unimplemented requirement. They are entirely human-owned path-to-production activities: maintainer code review (2.0 h), upstream PR submission and driving 35 GitHub workflows green (3.0 h), verifying the three configurations this Linux container cannot build (3.0 h), the two decisions the AAP deliberately left to a reviewer (2.0 h), design/balance sign-off (1.0 h), and merge with post-merge monitoring (1.0 h).

Three limits deserve emphasis. First, TILES could not be compiled because the container offers `libsdl3-dev 3.2.20` while `CMakeLists.txt:294` requires SDL3 ≥ 3.4.0; CURSES — the Makefile default and the configuration upstream CI itself exercises — was validated instead, and the change touches no frontend code. Second, the Emscripten/WebAssembly frontend was empirically confirmed to be unavailable rather than assumed: a real headless-Chrome session against the served web shell showed the game never boots because `cataclysm-tiles.js` and `cataclysm-tiles.data.js` 404 in the absence of `emcc`, with the `menuready` event never firing and the canvas never drawn. Third, the new channel is *inert until content adopts it* — no shipped game data references it, by deliberate AAP design.

### 8.3 Critical path to production

1. Maintainer review of a 136-line diff → 2. PR opened with the `pr-validator`-compliant body → 3. All 35 workflows green (this is where TILES, MSVC, emscripten, and CodeQL are exercised) → 4. The two reviewer-overridable decisions closed → 5. Balance sign-off → 6. Merge.

Steps 1 and 2 are the only true blockers; steps 3–5 can proceed in parallel.

### 8.4 Success metrics

| Metric | Target | Actual | Verdict |
|---|---|---|---|
| AAP requirements delivered | 5 of 5 | 5 of 5 | ✅ |
| AAP validation criteria met | 11 of 11 | 11 of 11 | ✅ |
| Diff budget | 3 UPDATE + 1 CREATE, +4 src lines | Exactly that, +136 / −0 total | ✅ |
| Test pass rate | 100 % | 38,208,297 / 38,208,297 assertions | ✅ |
| Build diagnostics | 0 | 0 across 709 TUs | ✅ |
| Suppressions added | 0 | 0 | ✅ |
| Identity default | Bit-for-bit | Baseline 1000 on both feature and no-seam binaries | ✅ |
| Out-of-scope files touched | 0 | 0 | ✅ |
| Completion (AAP-scoped hours) | — | **88.5 %** | On track |

### 8.5 Production readiness assessment

**Recommendation: APPROVE FOR HUMAN REVIEW AND MERGE, subject to the two reviewer-overridable decisions.**

The engineering risk carried by this change is unusually low, and the reason is structural rather than a matter of confidence: the identity default is not a conditional branch someone could later regress, it is a property of the existing absent-key-zero accessors; the save format is provably untouched because the enumeration is serialized by name and no `deserialize` path exists at all; and the feature is behaviourally dormant until content grants the enchantment. The residual items are decisions and platform confirmations, not defects. No unresolved issue exists inside the AAP scope, and the three pre-existing findings surfaced during validation (`--check-mods` hang, two hidden `[.]` failures, the PCH `-MMD` defect) were each proven independent of this change with explicit control experiments rather than waved away.

---

## 9. Development Guide

All commands below were executed in this container unless explicitly flagged. Working directory for every command:

```bash
cd /tmp/blitzy/Cataclysm-DDA/blitzy-fc167f32-38dd-47dd-aee4-1b2557a3f1ce_6d6df4
```

### 9.1 System prerequisites

| Requirement | Minimum | Verified in this container |
|---|---|---|
| OS | Linux / macOS / Windows | Ubuntu 25.10 container, 4 vCPU, 3.8 GB RAM |
| C++ compiler | GCC ≥ 9.3 · clang ≥ 13.0 · MinGW-w64 UCRT 14.2.0 · VS 2019 · XCode 11.4 | **g++-14 14.3.0** (used for the shipped build); default `g++` 15.2.0; clang++-19 19.1.7 |
| C++ standard | C++17 (`Makefile:533`, `CMakeLists.txt:270-272`) | ✅ |
| ncurses (wide) | `libncursesw` | 6.5.20250216 |
| zlib · gettext | any | 1.3.1 · msgfmt 0.23.1 |
| astyle | 3.x (formatting gate) | 3.1 |
| CMake (optional path) | ≥ 3.20 | 3.31.6 |
| ccache (optional) | any | 4.11.2 |
| Python (gate scripts) | 3.x | 3.13.7 |
| Test framework | Catch2 v2.13.10, **vendored** at `tests/catch/catch.hpp` | ✅ no install needed |
| Disk | ≥ 4 GB free | game binary 276 MB + test binary 359 MB + 709 objects |
| SDL3 (**only** for TILES) | **≥ 3.4.0** (`CMakeLists.txt:294`) | ❌ apt candidate is 3.2.20 ⇒ TILES not built |

Install the curses build prerequisites on Debian/Ubuntu (per `doc/c++/COMPILING.md:208`):

```bash
sudo apt-get install -y libncurses5-dev libncursesw5-dev build-essential astyle
```

### 9.2 Environment setup and dependency installation

**There are no application dependencies to install.** The project ships no `package.json`, `requirements.txt`, `Cargo.toml`, or equivalent — the only manifest in the tree is `pyproject.toml`, which configures the `black` formatter. Catch2 is vendored. This change adds no dependency and no new `#include`.

Optional: create an out-of-repo virtualenv for the Python-based CI gates so the working tree stays clean.

```bash
python3 -m venv /tmp/cata-venv
/tmp/cata-venv/bin/pip install flake8 cmakelang polib pyspellchecker regex
```

### 9.3 Build

```bash
# MANDATORY after ANY header edit — PCH collapses -MMD dependency output (see 9.7 #2)
make clean

# CURSES build with tests (the configuration validated for this change)
make -j4 COMPILER=g++-14 CCACHE=1 RELEASE=1 LINTJSON=0 TESTS=1
```

Expected: exit 0 with **zero** warnings and **zero** errors across **709 translation units** (458 engine + 249 test). Artifacts produced in the repository root and `tests/`:

```
cataclysm        276,661,352 bytes
cataclysm.a        8,452,130 bytes
tests/cata_test  359,307,608 bytes
chkjson              550,872 bytes
zzip
```

Set `CCACHE=0` when you must defeat a cached compile result. CMake is an alternative path:

```bash
cmake -B build -DCMAKE_BUILD_TYPE=Release -DCURSES=ON -DTILES=0 -DSOUND=0 -DBUILD_TESTING=ON .
cmake --build build -j4
```

### 9.4 Startup

This is a **local terminal/SDL application** — there is no server to start, no port to bind, and no service ordering. Launch it directly:

```bash
./cataclysm                                   # curses UI in the current terminal
./cataclysm --user-dir=my_user_dir/           # isolate saves/config to a scratch directory
```

Under automation, drive it through a real PTY; it requires a terminal of at least 80×24.

### 9.5 Verification steps

Each block shows the exact command and the output observed here.

```bash
# 1) Binary smoke tests
./cataclysm --version
#   Cataclysm Dark Days Ahead: 3e48b96a0c
#   -tiles, -sound
#   data dir: data/     user dir: ./            (exit 0)
./cataclysm --help                              # exit 0, prints the CLI reference
./chkjson                                       # exit 0

# 2) The feature test  — 22 assertions, ~22 s
./tests/cata_test "Enchantment_SKILL_TRAINING_MULTIPLIER_test" \
  --rng-seed 1 --order lex --user-dir=test_user_dir_1/
#   All tests passed (22 assertions in 1 test case)

# 3) Adjacent regression surface — 12,466 assertions, ~35 s
./tests/cata_test "[enchantments],[magic],[skill]" \
  --rng-seed 1 --order lex --user-dir=test_user_dir_2/
#   All tests passed (12466 assertions in 32 test cases)

# 4) Test-name conformance gate — 1,910 assertions
./tests/cata_test "enforce_normalized_test_cases" \
  --rng-seed 1 --order lex --user-dir=test_user_dir_3/
#   All tests passed (1910 assertions in 1 test case)

# 5) Inventory of the suite
./tests/cata_test --list-tests   | tail -2      # 1846 test cases
./tests/cata_test --list-tags    | tail -2      # 536 tags
```

Full suite — use the repository's own three batches (`tests/Makefile:76`). **Each batch exceeds a 300 s interactive inactivity timeout, so launch detached:**

```bash
setsid nohup ./tests/cata_test "crafting_skill_gain"         --rng-seed 1 --order lex --user-dir=test_user_dir_b1/ > b1.log 2>&1 &
setsid nohup ./tests/cata_test "[slow] ~crafting_skill_gain" --rng-seed 1 --order lex --user-dir=test_user_dir_b2/ > b2.log 2>&1 &
setsid nohup ./tests/cata_test "~[slow] ~[.]"                --rng-seed 1 --order lex --user-dir=test_user_dir_b3/ > b3.log 2>&1 &
# or simply:  make check      # Makefile:1654 -> tests/Makefile:81, runs all three batches
```

Expected across the three batches: **1,846 cases / 38,208,297 assertions, 0 failed.**

Quality gates:

```bash
make astyle-check
#   astyle -V: Artistic Style Version 3.1
#   no astyle regressions                       (exit 0)

astyle --dry-run --options=.astylerc \
  src/magic_enchantment.h src/magic_enchantment.cpp src/character.cpp \
  tests/enchantment_skill_training_test.cpp
#   Unchanged  (x4)

python3 build-scripts/validate_json.py
#   All 6571 JSON files healthy.                (exit 0)

make -k astyle-fast style-all-json-parallel && git diff --quiet   # linter.yml parity
PATH=/tmp/cata-venv/bin:$PATH make python-check                    # flake8, exit 0
```

Clean up scratch user directories afterwards so the tree stays clean:

```bash
rm -rf test_user_dir_* b1.log b2.log b3.log
git status --porcelain --untracked-files=all      # expect 0 lines
```

### 9.6 Example usage — the feature's JSON contract

Add the value to any enchantment's `values` array. Semantics are `(amount + add) × (1 + multiply)`; `multiply: 1.0` doubles practical XP; omitting the value leaves training bit-for-bit unchanged.

```json
{
  "type": "enchantment",
  "id": "ench_fast_learner",
  "condition": "ALWAYS",
  "has": "WORN",
  "values": [ { "value": "SKILL_TRAINING_MULTIPLIER", "multiply": 1.0 } ]
}
```

Both terms are honoured, and they may be combined:

```json
{ "value": "SKILL_TRAINING_MULTIPLIER", "add": 250, "multiply": 0.5 }
```

Verified at runtime: a mod containing both objects loaded cleanly ("Blitzy Runtime Probe pack load time:: 316us", "Game data loaded", exit 0, zero `debugmsg`), while the same mod with token `SKILL_TRAINING_MULTIPLIER_BOGUS` was rejected with `Invalid enum string 'SKILL_TRAINING_MULTIPLIER_BOGUS' for 'enchant_vals::mod'`, exit 255.

To grant the channel inside a C++ test, follow the shipped pattern:

```cpp
JsonObject jo = json_loader::from_string(
    R"({ "values": [ { "value": "SKILL_TRAINING_MULTIPLIER", "multiply": 1.0 } ] })" );
enchantment ench;
REQUIRE_NOTHROW( ench.load( jo ) );
guy.enchantment_cache->force_add( ench, guy );
// …measure…
guy.recalculate_enchantment_cache();   // drops a directly injected value
```

### 9.7 Troubleshooting

1. **`error: enumeration value 'SKILL_TRAINING_MULTIPLIER' not handled in switch [-Werror=switch]`** — the `enum_to_string` case is missing. `src/magic_enchantment.h` and `src/magic_enchantment.cpp` must always change together; the switch has no `default:` label and the build uses `-Werror -Wall`. (Reproduced deliberately as a control.)
2. **Stale objects after editing a header** — the PCH collapses `-MMD` output, so `obj/*.d` lists no project headers (`grep -l magic_enchantment.h obj/*.d` matches **0 of 447**). Always `make clean` after a header edit; add `CCACHE=0` to defeat a cached compile.
3. **A long test run appears to fail with SIGINT around 300 s** — that is a shell inactivity timeout, not a test failure. Re-run detached with `setsid nohup` (see 9.5).
4. **`./cataclysm --check-mods` never returns** — pre-existing defect: `main.cpp:778` takes `else if( cli.check_mods )` and skips `catacurses::init_interface()`, then `main.cpp:787` `game_ui::init_ui()` → `ensure_term_size()` spins with curses uninitialised. Use `./chkjson` plus `python3 build-scripts/validate_json.py`, or the `cata_test` data-load path, instead.
5. **`--jsonverify` returns suspiciously fast** — it is shallow in this build (`main.cpp:794` → `game::load_static_data()`). Use `chkjson` and the `cata_test` load path for full-data verification.
6. **Two hidden `[.]` tests fail** (`crafting_with_a_companion`, `on_load-sane-values`) — pre-existing, identical on a feature-less binary, and excluded by the project's own CI filter `~[.]`.
7. **The IWYU gate dirties the working tree** — run it read-only. Its `fix_include` step previously rewrote 29 upstream files and invalidated 41 translation units, requiring a full rebuild and re-test.
8. **CMake cannot find SDL3 for a TILES build** — SDL3 **≥ 3.4.0** is required (`CMakeLists.txt:292-294`). Build CURSES (the Makefile default) or install a newer SDL3.
9. **The new test does not appear in `cata_test`** — do **not** add build-file entries. All three build systems glob the directory (`tests/CMakeLists.txt:4`, `tests/Makefile:7`, `msvc-full-features/Cataclysm-test-vcpkg-static.vcxproj:186`). Rebuild instead.
10. **`enforce_normalized_test_cases` fails after you add a test** — test-case names may contain only `a-zA-Z0-9`, underscore, hyphen, plus, and slash (`tests/normalized_test_names_test.cpp:19-25`). No spaces — hence `Enchantment_SKILL_TRAINING_MULTIPLIER_test`.
11. **A test measures a delta of 0** — read raw XP. `SkillLevel::exercise(bool raw)` divides by `100 × (level+1)²` when `raw` is false, which truncates to 0 at level 0. Use `exercise( true )`.
12. **The second and third measurements in a practice test read 0** — `Character::practice` drains the focus pool, so focus must be re-pinned (`set_focus( 100 )`) before *every* measurement, not once at the start.

---

## 10. Appendices

### A. Command Reference

| Purpose | Command |
|---|---|
| Clean (mandatory after header edits) | `make clean` |
| Build engine + tests (CURSES) | `make -j4 COMPILER=g++-14 CCACHE=1 RELEASE=1 LINTJSON=0 TESTS=1` |
| Build tests only | `make tests` |
| Full test suite (3 batches) | `make check` |
| Single test case | `./tests/cata_test "<name>" --rng-seed 1 --order lex --user-dir=<dir>/` |
| Tag selection | `./tests/cata_test "[enchantments],[magic],[skill]" --rng-seed 1 --order lex --user-dir=<dir>/` |
| List tests / tags | `./tests/cata_test --list-tests` · `--list-tags` |
| Formatting gate | `make astyle-check` |
| Apply formatting | `make astyle` (or `make astyle-fast`) |
| Per-file format check | `astyle --dry-run --options=.astylerc <file…>` |
| JSON validation | `./chkjson` · `python3 build-scripts/validate_json.py` · `make RELEASE=1 style-json` |
| Linter workflow parity | `make -k astyle-fast style-all-json-parallel && git diff --quiet` |
| Python gate | `PATH=/tmp/cata-venv/bin:$PATH make python-check` |
| CMake lint | `PATH=/tmp/cata-venv/bin:$PATH python3 -m cmakelang.lint <files> -c .cmake-format.yml` |
| clang-tidy (CI parity) | `CATA_CLANG_TIDY=clang-tidy CATA_BUILD_DIR=build ./build-scripts/clang-tidy-wrapper.sh -quiet -p build <file>` |
| IWYU (CI parity) | `make includes -j4` then `python3 build-scripts/ci-iwyu-run.py` |
| Runtime smoke | `./cataclysm --version` · `./cataclysm --help` |
| Review this change | `git diff f38c2fbae3..3e48b96a0c` · `git log --oneline f38c2fbae3..3e48b96a0c` |

### B. Port Reference

**No ports are used.** Cataclysm-DDA is a local terminal/SDL desktop application: it opens no listening socket, exposes no HTTP or RPC surface, and connects to no database or message broker. This change introduces none. The only port that appeared during this assessment was an ephemeral `127.0.0.1:8901` static file server, created solely to load the Emscripten HTML shell in a browser for §4.4 and shut down immediately afterwards — it is not part of the application.

### C. Key File Locations

| Path | Role |
|---|---|
| `src/magic_enchantment.h:156` | **CHANGED** — `SKILL_TRAINING_MULTIPLIER` enum member, before `NUM_MOD` |
| `src/magic_enchantment.h:448-451` | `enum_traits<enchant_vals::mod>::last = NUM_MOD` — **unchanged**, extends automatically |
| `src/magic_enchantment.cpp:181` | **CHANGED** — `enum_to_string` case (98 chars, inside `*INDENT-OFF*`) |
| `src/character.cpp:2551-2552` | **CHANGED** — `modify_value` call on `amount` inside `Character::practice` |
| `tests/enchantment_skill_training_test.cpp` | **NEW** — 132-line Catch2 verification test |
| `src/magic_enchantment.cpp:1263-1268` | `enchant_cache::modify_value` — `(value + add) × (1 + multiply)` |
| `src/magic_enchantment.cpp:1155-1158` | `get_value_add` — returns 0 for absent keys (the identity-default mechanism) |
| `src/skill.cpp:350-402` | `SkillLevel::train` — downstream consumer |
| `src/creature.h:945` | `pimpl<enchant_cache> enchantment_cache` — public, always constructed |
| `src/savegame.cpp:82` | `savegame_version = 39` — unchanged |
| `src/activity_actor.cpp:12463` | NPC-teaching `practice()` call site (deferral subject) |
| `doc/JSON/MAGIC.md:988` | `### ID values` table; alphabetical slot for the deferred row is between `SKILL_RUST_RESIST` (:1082) and `SLEEPINESS` (:1083) |
| `.astylerc` · `.clang-tidy` | Formatting (`--max-code-length=100`) and static-analysis configuration |
| `Makefile:103-118` · `:533` · `:1613` · `:1651` · `:1654` | Warning flags · C++17 · `astyle-check` · `tests` · `check` |
| `tests/Makefile:7` · `:76` | Test source glob · the three CI batches |
| `tests/CMakeLists.txt:4` · `msvc-…-static.vcxproj:186` | CMake and MSVC test globs |
| `.github/workflows/pr-validator.yml:15` | PR description regex |
| `blitzy/screenshots/` · `blitzy/screen_recordings/` | §4.4 browser evidence (untracked assessment artifacts) |

### D. Technology Versions

| Component | Version | Source |
|---|---|---|
| C++ standard | C++17 | `Makefile:533`, `CMakeLists.txt:270-272` |
| GCC (shipped build) | 14.3.0 (`g++-14`) | measured |
| GCC (container default) | 15.2.0 | measured |
| clang | 19.1.7 (also validated with clang-20) | measured |
| CMake | 3.31.6 (project minimum 3.20) | measured |
| Catch2 | v2.13.10 (vendored, `tests/catch/catch.hpp`) | measured |
| astyle | 3.1 | measured |
| ccache | 4.11.2 | measured |
| ncursesw | 6.5.20250216 | measured |
| zlib · gettext | 1.3.1 · 0.23.1 | measured |
| Python | 3.13.7 | measured |
| git-lfs | 3.7.1 | measured |
| IWYU | 0.23 (clang-19) | validation log |
| flake8 · cmakelang | 7.1.0 · 0.6.13 | validation log |
| `savegame_version` | 39 (unchanged) | `src/savegame.cpp:82` |
| SDL3 (TILES only) | **required ≥ 3.4.0**; apt candidate 3.2.20 ⇒ unavailable | `CMakeLists.txt:294`, measured |

### E. Environment Variable Reference

**This change introduces no environment variable.** Behaviour is driven entirely by enchantment JSON authored in game data or mods. The variables below are build- and gate-time knobs that already existed.

| Name | Kind | Purpose | Value used here |
|---|---|---|---|
| `COMPILER` | make | Compiler selection | `g++-14` |
| `RELEASE` | make | Optimised build | `1` |
| `TESTS` | make | Build `tests/cata_test` | `1` |
| `CCACHE` | make | Enable/disable ccache | `1` normally; `0` to force recompilation |
| `LINTJSON` | make | JSON lint during build | `0` (run separately) |
| `TILES` · `SOUND` · `LOCALIZE` | make | Frontend / audio / i18n | `0` (CURSES build) |
| `NATIVE` | make | Cross-target (e.g. `emscripten`) | unset |
| `BUILD_PREFIX` · `ODIR` | make | Artifact naming / object dir | defaults |
| `CATA_CLANG_TIDY` · `CATA_BUILD_DIR` | gate | clang-tidy wrapper inputs | `clang-tidy` · `build` |
| `PATH` | gate | Reach the out-of-repo gate virtualenv | prepend `/tmp/cata-venv/bin` |
| `TERM` | runtime | Curses terminal type | `xterm-256color` for the PTY run |

Runtime configuration uses CLI flags, not environment variables: `--user-dir`, `--basepath`, `--world`, `--seed`, `--noverify`.

### F. Developer Tools Guide

| Tool | Use | In-repo reference |
|---|---|---|
| `cata_test` (Catch2) | All C++ testing; filter by name or tag; `--rng-seed`, `--order`, `--user-dir` | `doc/c++/TESTING.md`, `tests/Makefile` |
| astyle + `.astylerc` | Mandatory formatting (1TBS, 4-space indent, `--max-code-length=100`) | `doc/c++/CODE_STYLE.md`, `.github/workflows/astyle.yml` |
| clang-tidy + `CataAnalyzerPlugin` | Static analysis under `WarningsAsErrors: '*'`; the repo ships its own plugin | `.clang-tidy`, `tools/clang-tidy-plugin/`, `build-scripts/clang-tidy-wrapper.sh` |
| include-what-you-use | Include hygiene; **run read-only** | `.github/workflows/iwyu.yml`, `build-scripts/ci-iwyu-run.py`, `build-scripts/iwyu-mappings/cata.imp` |
| `chkjson` · `validate_json.py` · `style-json` | JSON integrity and formatting over ~6.5 k data files | `src/chkjson/`, `build-scripts/validate_json.py` |
| flake8 · cmakelang | Python and CMake linting | `.flake8`, `.cmake-format.yml` |
| gettext / `update_pot.sh` · `pot_diff.py` | Translation-template drift detection | `lang/`, `.github/workflows/text-changes-analyzer.yml` |
| ccache | Build acceleration; set `CCACHE=0` to force a true recompile | `Makefile` |
| Compilation docs | Per-platform build recipes and the support matrix | `doc/c++/COMPILING*.md`, `doc/c++/COMPILER_SUPPORT.md` |
| Modding / magic docs | Enchantment JSON contract and the `values` ID table | `doc/JSON/MAGIC.md`, `doc/MODDING.md` |

### G. Glossary

| Term | Meaning |
|---|---|
| **AAP** | Agent Action Plan — the authoritative specification governing this change |
| **`SKILL_TRAINING_MULTIPLIER`** | The new enchantment value that scales practical skill XP earned from hands-on practice |
| **Enchantment channel** | One member of `enchant_vals::mod`; a named modifier slot addressable from JSON |
| **`enchant_cache`** | Per-creature aggregate of all active enchantment values; derived state, rebuilt rather than persisted |
| **`modify_value`** | `(value + add) × (1 + multiply)` — the arithmetic every channel goes through |
| **Practical XP / exercise** | Experience earned by *doing*, accumulated in `SkillLevel::_exercise` |
| **Knowledge / theory XP** | `SkillLevel::_knowledgeExperience`; derived from the same `amount` inside `train()` |
| **Seam** | The single insertion point in `Character::practice` where the modifier is applied |
| **`NUM_MOD`** | Sentinel terminating `enchant_vals::mod`; bounds the enum-to-string lookup map via `enum_traits::last` |
| **`*INDENT-OFF*`** | astyle directive bracketing the string-table region, which is why its cases use 12-space indentation |
| **Identity default** | The requirement that a character with no such enchantment trains at a bit-for-bit unchanged rate |
| **VC-1 … VC-11** | The AAP's numbered validation criteria (§0.5.3) |
| **ESP-1 … ESP-7** | The AAP's enterprise-standard commitments adopted in the absence of user rules (§0.6) |
| **OOS-1 … OOS-5** | Out-of-scope findings surfaced during validation, each proven independent of this change |
| **`[.]` tests** | Catch2 hidden tests (benchmarks/statistical probes) excluded by the project's own `~[.]` CI filter |
| **`clear_avatar()`** | Test helper resetting the shared avatar; notably does **not** rebuild the enchantment cache |
| **`force_add`** | Injects an enchantment into a cache directly, bypassing `has`/`condition` gating — the test's grant mechanism |
| **PA1 / PA2 / PA3** | Blitzy methodologies for AAP-scoped completion, hours estimation, and risk identification |