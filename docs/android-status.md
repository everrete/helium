# Android status

## Working
- `chrome_public_apk` builds and runs on `arm64` (tested on Pixel 11 Pro XL)
- Shared C++ privacy patches (ungoogled-chromium, `safe_browsing_mode=0`, search engines, `!bangs`, fingerprinting noise, network/crash tweaks)
- Tooling (`prune_binaries.py --keep-android`, `clone.py --pgo android`, `update_lists.py` `.java`/`.kt`)

## Missing
- Extensions / uBlock Origin
- Containers (`enable_containers` is desktop-only)
- Android UI for Helium settings and onboarding
- Regenerated `domain_substitution.list` for `chrome/android/`
- Separate `helium-android` platform repo (branding, icons, package ID, Java endpoint patches, CI/signing)
