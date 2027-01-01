# Release checklist

Pushing a `v*` tag runs Core DSP tests and Desktop preview against the tagged source. The tag must match the application version with a leading `v`. For the final release, commit an empty prerelease suffix and use `v1.0.0`. Use the installer pair from that successful tagged run for publication.

Next target **1.0.0 stable**. Use the [stable acceptance plan](RELEASE_1_0_AUDIT.md)
for the upcoming release. The alpha checklist below records the earlier release process.

Test Windows with and without the x64 runtime. Verify the native audio plugins on real inputs. Bundle the four Qt archives listed in `resources/licenses/RUNTIME_SOURCES.json`.

## Publish the stable 1.0.0 release

1. Verify the empty `STRINGS_PRERELEASE` default and `preview: false` metadata.
   Complete hardware acceptance and dependency review. Tag the approved commit
   as `v1.0.0` and wait for both tagged workflows to pass.
2. Download the Windows and macOS installer artifacts from the same tagged Desktop
   preview run. Extract their installers, SHA256 files, and JSON manifests together.
3. Verify the six files against the tag commit and Desktop preview run number.

   ```sh
   python3 scripts/verify_release_assets.py /path/to/installers \
     --version 1.0.0 --revision FULL_COMMIT_SHA --build-number RUN_NUMBER
   ```

4. Check the runtime audit for that build. Prepare the matching dependency
   source bundle and its SHA256 according to [Third-party notices](THIRD_PARTY_NOTICES.md).
5. Create a draft GitHub Release for `v1.0.0` with English and Hungarian notes.
   Attach both installers with their checksums and manifests, plus the source bundle
   and its checksum. Review the draft, then publish it as a stable release.


## Record hardware acceptance for the stable candidate

Robert confirmed that the installer and tuner worked on Windows x64 and macOS Apple Silicon. The [build 157 test sheet](RC_157_ACCEPTANCE_HU.md) lists the packages and remaining checks.

Robert confirmed that the installer and application worked on Windows x64 and macOS Apple Silicon for 1.0.0-rc.1 build 113. See the [hardware test record](HARDWARE_TEST_RESULTS_HU.md#2026-11-23--100-rc1-113-as-build) for the result and its scope.

Use the two installers from the same successful Desktop preview run. Record
the version, full source commit, run number, OS version, audio interface,
input channel and instrument for each session. Verify the downloaded installer
pair using the procedure below, with the candidate's actual version.

| Scenario | Record |
| --- | --- |
| Each advertised tuning, including five-string bass B0 and seven-string guitar B1 | Reference tuner or signal source, string, expected and measured cents, and time to a steady reading |
| Input disconnected and reconnected while listening | Whether stale pitch clears, what status appears, and whether capture resumes automatically or after reselection |
| Microphone access denied, then restored | Status shown, recovery steps and whether an app restart was necessary |
| Upgrade from the published alpha, then uninstall | Installer result, retained settings and whether the app was removed |

Set pass criteria for accuracy and settling time before collecting measurements.
Mark each result Pass, Fail or Not tested, and record omissions and failures
with reproduction steps. Keep the candidate results separate from the
[historical alpha feedback](HARDWARE_TEST_RESULTS_HU.md).

## Historical alpha checklist

Target preview: 0.2.0-alpha.1, Windows x64 and macOS arm64. These are release gates,
not a claim that the current commit has passed CI or hardware validation.

- [ ] All required tests and both desktop builds pass for the final commit.
- [ ] Version, About, build metadata, source revision and package names agree.
- [ ] Downloaded inner ZIP matches its SHA256 checksum.
- [x] User-reported Mac/SSL 2+ and Windows 10/UCG-102 trials are recorded with limits.
- [ ] Explicit weak/overloaded input and microphone-denial trials are complete.
- [ ] Release-blocking defects are fixed and retested.
- [ ] Actual shipped dependencies have complete notices/licences/source review.
- [ ] Supported OS versions and architectures are validated and documented.
- [x] Ad-hoc signing, missing publisher signatures and notarization status are documented.
- [ ] Final commit, tag, release notes, known limitations and package checksums are fixed.
- [ ] Approved packages are attached to the GitHub Release.

Additional platforms, VST3 and publisher-signed/notarized packages are separate
milestones. Detailed historical checkmarks: [Hungarian checklist](RELEASE_CHECKLIST_HU.md).

## Verify the first public preview candidate

1. Choose a final `main` commit and wait for **Core DSP tests** and
   **Desktop preview** to succeed on that revision. Note the Desktop preview
   run number and check that both installer smoke jobs passed.
2. Download both `-installer` artifacts from that same run. Extract the EXE,
   PKG and their adjacent `.sha256` and `.json` files into one directory.
   Keep the developer and audit artifacts for dependency review.
3. Verify the six files using the expected version, full commit SHA and run
   number from GitHub Actions.

   ```sh
   python3 scripts/verify_release_assets.py /path/to/installers \
     --version 0.2.0-alpha.1 --revision FULL_COMMIT_SHA --build-number RUN_NUMBER
   ```

   Use these six files as the installer attachments. Keep the audit and
   developer artifacts separately for the dependency review.
4. Review the actual shipped runtime and finish the dependency notices and
   source-availability work. Track the remaining items in
   [Third-party notices](THIRD_PARTY_NOTICES.md). Prepare the verified source
   archives and licence materials alongside the installer attachments. Download
   the four Qt archives listed in `resources/licenses/RUNTIME_SOURCES.json` into
   a single directory and prepare the source bundle.

   ```sh
   python3 scripts/prepare_release_sources.py /path/to/source-archives \
     /path/to/StringScaleTuner-Qt-6.8.3-sources.zip
   ```

   Confirm that the new Windows package excludes Microsoft DLLs and FFmpeg,
   the actual payload versions match the source bundle, and the modified
   library instructions work on the supported platforms.
5. Once the gates above are satisfied, prepare a GitHub pre-release for the
   exact verified commit, using the [English release notes](RELEASE_NOTES.md)
   and linking the [Hungarian notes](RELEASE_NOTES_HU.md). Attach the six
   verified installer files, the source ZIP and its checksum. Check the draft
   before publishing the pre-release.
