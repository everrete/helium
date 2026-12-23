# Android status

## Working
- `chrome_public_apk` builds and runs on `arm64` (real hardware) and `x64` (Android 15 emulator)
- Extensions & uBlock Origin (MV2 component extension via `is_desktop_android = true` + MV2 action API schemas)
- Helium Android Settings UI (`HeliumSettings` fragment: fingerprint noise, GPC, Helium services + consent, `!bangs`, uBlock filter lists, extension downloads proxy, omnibox history/bookmark suggestions; dead Google/Safety Hub entries hidden)
- Third-party password managers (Bitwarden etc.) through Android autofill: used automatically when Android's autofill service is not Google's; opt out in Settings > Autofill and passwords > Autofill settings
- Shared C++ privacy patches (ungoogled-chromium, `safe_browsing_mode=0`, search engines, `!bangs`, fingerprinting noise, network/crash tweaks)
- Android domain substitution (`chrome/android/` and `components/*/android/` main source entries in `domain_substitution.list`)
- Tooling (`prune_binaries.py --keep-android`, `clone.py -p android`, `update_lists.py` `.java`/`.kt`)
- Platform layer (`platform/`: branding, icons, `net.imput.helium`, Java endpoint patches, APK signing script, GitHub Actions workflow)

## Missing / Deferred
- Containers (`enable_containers` is desktop-only)
- Dedicated Android onboarding flow (currently uses Chromium FRE + Helium Settings services toggle)
- Pushing `platform/` to its own standalone git repo / configuring CI release keystore secrets
