> **Requires:** iOS 16.0 or later. iOS 26 and iOS 27 up to 27.3 beta 1 use worse_query (or hotd0g with **Prefer hotd0g**); iOS 16/17/18 and iOS 27.3 beta 2+ use hotd0g. Tested through hotd0g on iOS 16 and 18.5.
> **hotd0g needs:** a signature and provisioning profile with `com.apple.developer.siri`. On iOS 18 and iOS 27 it also needs a FileProvider carrier bookmark; iOS 16/17 reach the folders without one. Where worse_query works (iOS 26/27), the carrier is optional and only speeds up listing. Without Siri the app still opens its own folders and says why other apps' data stays closed; see [Signing: hotd0g](https://github.com/kolbicz/WQFiles#signing-hotd0g-ios-161718).

# Worse Query Files 0.9.60

WQ Files now runs on iOS 16, 17 and 18, and keeps working on iOS 27.3 beta 2 and later, through a second sandbox escape: hotd0g. It lists app folders directly, so the hours-long "Scan all files?" pass isn't needed where it works.

## New

- **hotd0g on iOS 16, 17 and 18:** the sandbox escape from [lostfnm/hotd0g](https://github.com/lostfnm/hotd0g) reaches everything under `/var/mobile`: App Data, App Groups, Extension Data, Internal Daemons, Media and Library. It takes over on iOS 27.3 beta 2+, where Apple patched worse_query. worse_query is never used before iOS 26, and a saved **worse_query only** setting is treated as Automatic there.
- **No full-file scan with hotd0g:** the app, extension and daemon folders are listed directly. If hotd0g can't reach them, WQ Files says why (missing Siri entitlement, missing carrier bookmark) instead of offering a scan that couldn't open what it found.
- **Prefer hotd0g on iOS 26/27:** in **Settings → Troubleshooting → Access Route**, **Prefer hotd0g** now also lists the app, extension and daemon folders through hotd0g, so they load in seconds without a scan. If hotd0g can't, WQ Files falls back to worse_query's listing. **Automatic** is unchanged.
- **hotd0g Local Setup:** **Settings → Troubleshooting → hotd0g Local Setup** shows whether the build is signed for hotd0g and saves a FileProvider bookmark from any folder under **On My iPhone** (the folder is not read), with iCloud Drive off too. Saving it, or choosing **Prefer hotd0g**, runs a real test and reports the result or the exact error.
- **Signing for hotd0g:** `entitlements-hotd0g.plist` and `WQ_ENTITLEMENTS=` in `build.sh`. The Log and Settings say when the signature lacks `com.apple.developer.siri` (XPC `4097`).

## Changed

- **Only what can be reached is shown.** hotd0g can't reach `/var/containers`, so where it is the only route **System Data** and **System Groups** are hidden, and the Containers note says what hotd0g covers. iOS 27.3 beta 2+ used to show both and then fail to open them.
- **App Group not required with hotd0g:** on iOS 16/17/18 and 27.3 beta 2+ a missing App Group no longer fails the startup check or blocks the app lists. worse_query still needs it on iOS 26/27.
- **Reset Access Cache** is hidden where worse_query doesn't exist; it only repairs worse_query's cache.
- **iOS 16.0 is the minimum**; iOS 15 and older still show the notice.

## Fixed

- **App icons:** when neither UIKit nor the app's bundle gives an icon, WQ Files also asks LaunchServices for the rendered icon. Where that's refused, **App Store Icons** and **Choose Icon** still apply.
- **App names on iOS 16/17/18:** the app database is found by listing the daemon folders through hotd0g, not by a file-id scan.
- **Startup check:** on iOS 16/17/18 it reports the hotd0g result, and "Other apps' folders" points to the Siri signing or carrier fix.

## Credit

hotd0g: Simon Münch (lostfnm), GPL-3.0-or-later. Diagnostics, Photos-to-Library routing and direct listing adapted from iOSVNNews/M7C10 and rooootdev/blobswap (GPL-3.0-or-later). worse_query: Taj C (forcequit), GPL-3.0-or-later.
