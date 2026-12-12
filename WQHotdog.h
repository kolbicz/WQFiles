//
//  WQHotdog.h
//  WQ Files
//
//  hotd0g by Simon Münch (lostfnm), https://github.com/lostfnm/hotd0g,
//  GPL-3.0-or-later. A second sandbox-escape route, independent of
//  worse_query.
//
//  siriactionsd vends com.apple.siri.VoiceShortcuts.xpc, whose
//  -resolveBookmarkData: turns a caller-supplied bookmark into a sandbox
//  extension without the access check its siblings have, and never checks the
//  bookmark's FileProvider signature. By forging the FileProvider identifier
//  we make a provider resolve a file outside its own tree:
//    - PhotosFileProvider accepts "../" and reaches /private/var/mobile,
//      .../Containers, .../Media and .../Library;
//    - LocalStorage accepts fid=<inode> and is the fallback for Library.
//
//  The daemon hands back a sandbox-extension token. Consumed, it yields a
//  handle just like a worse_query token: the same sandbox_extension_release
//  frees it, so wq_grant holds and evicts both the same way.
//
//  The XPC connection needs the com.apple.developer.siri entitlement (or a
//  development signature). Without it the kernel interrupts the connection
//  with NSCocoaErrorDomain 4097; wq_hotdog_entitled() and wq_hotdog_status()
//  say so, and the UI turns that into an actionable message.
//

#ifndef WQHotdog_h
#define WQHotdog_h

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

// A consumed sandbox-extension handle for `path` (>= 0), or a negative code:
//   -1 unsupported path (not under a reachable root)
//   -2 the Shortcuts service can't be reached on this device
//   -3 the target can't be located (no inode for a Library path)
//   -4 the daemon returned no token (denied, or the forge was rejected)
//   -5 the token could not be consumed, or didn't open the target
// Release the handle with sandbox_extension_release, exactly like a
// worse_query handle. Paths must be in /private/var/... form.
int64_t wq_hotdog_token(NSString *path);

// The roots hotd0g can reach: /private/var/mobile, .../Containers,
// .../Media and .../Library. NO for anything else, so callers can skip the
// attempt.
BOOL wq_hotdog_supports(NSString *path);

// Whether the Shortcuts XPC service answered at least once this run. Connects
// lazily on the first call; a failed connect is remembered for a few seconds
// so later calls don't stall. Costs one XPC round trip the first time.
BOOL wq_hotdog_available(void);

// Whether this signature may talk to the Siri Shortcuts service. A free
// AltStore/SideStore certificate usually cannot: hotd0g then fails with XPC
// 4097 and the only fix is a Siri-enabled (or development) signature.
BOOL wq_hotdog_entitled(void);

// A short, user-facing reason for the last hotd0g failure ("no FileProvider
// carrier", "signing lacks com.apple.developer.siri (XPC 4097)", ...). Never
// nil; starts as "not probed yet".
NSString *wq_hotdog_status(void);

// The folder's children as full paths (like wq_enumerate), listed after
// hotd0g granted the folder (nil when hotd0g can't reach it). This is what
// replaces the multi-hour inode scan on iOS 18: the container parents become
// ordinary readable folders once granted.
NSArray<NSString *> * _Nullable wq_hotdog_list_dir(NSString *path);

// Save a real FileProvider bookmark supplied by UIDocumentPicker. A folder
// under "On My iPhone" works without iCloud Drive. Only the bookmark and its
// opaque FileProvider prefix are kept; the selected folder is not read.
// Choosing a new item replaces the previous carrier and makes it immediately
// available, including after an earlier automatic lookup failed.
BOOL wq_hotdog_set_carrier_url(NSURL *url);

// Whether a valid persisted or discoverable carrier is available. This is a
// local check and does not connect to XPC or enumerate FileProvider.
BOOL wq_hotdog_has_carrier(void);

// Forget the connection/carrier caches: the next call connects and looks for
// a carrier again. Used by the Settings diagnostics and after a picker result.
void wq_hotdog_reset(void);

NS_ASSUME_NONNULL_END

#endif /* WQHotdog_h */
