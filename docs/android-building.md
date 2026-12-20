# Building for Android

Requires a Linux x86_64 host, ~45 GB free disk, and Python 3 (`httplib2`, `six`, `pillow`, `requests`).

1. Add `linux-x64` and `android` tarballs from `tarballs.imput.net` to a `downloads.android.ini` alongside `downloads.ini` (`base`).
2. Fetch, unpack, prune, and patch:
   ```bash
   python3 utils/downloads.py retrieve -i downloads.ini downloads.android.ini deps.ini -c build/download_cache
   python3 utils/downloads.py unpack -i downloads.ini downloads.android.ini deps.ini -c build/download_cache build/src
   python3 utils/prune_binaries.py --keep-build-dependencies --keep-android build/src pruning.list
   python3 utils/patches.py apply build/src patches
   python3 utils/domain_substitution.py apply -r domain_regex.list -f domain_substitution.list build/src
   python3 utils/name_substitution.py --sub -t build/src --backup-path build/namesubs.tar
   python3 utils/i18n_apply.py -t build/src
   python3 utils/generate_resources.py resources/generate_resources.txt resources
   python3 utils/replace_resources.py resources/helium_resources.txt resources build/src
   ```
3. Put `flags.gn` + these lines into `build/src/out/Default/args.gn`:
   ```gn
   target_os = "android"
   target_cpu = "arm64"
   is_official_build = true
   is_debug = false
   chrome_pgo_phase = 0
   symbol_level = 0
   ```
4. Build:
   ```bash
   cd build/src
   ./buildtools/linux64/gn gen out/Default --fail-on-unused-args
   SISO_PATH="$PWD/third_party/siso/cipd/siso" python3 third_party/depot_tools/autoninja.py -C out/Default chrome_public_apk
   ```

APK output: `build/src/out/Default/apks/ChromePublic.apk`.
