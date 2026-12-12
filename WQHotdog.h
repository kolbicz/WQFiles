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
//    - PhotosFileProvider accepts "../" and reaches
//      /private/var/mobile/Containers and /private/var/mobile/Media;
//    - LocalStorage accepts fid=<inode> and reaches /private/var/mobile/Library.
//
//  The daemon hands back a sandbox-extension token. Consumed, it yields a
//  handle just like a worse_query token: the same sandbox_extension_release
//  frees it, so wq_grant holds and evicts both the same way. This is a
//  prototype: it is not tried on a device yet.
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
//   -5 the token could not be consumed
// Release the handle with sandbox_extension_release, exactly like a
// worse_query handle. Paths must be in /private/var/... form.
int64_t wq_hotdog_token(NSString *path);

// The roots hotd0g can reach: /private/var/mobile/Containers, .../Media and
// .../Library. NO for anything else, so callers can skip the attempt.
BOOL wq_hotdog_supports(NSString *path);

// Whether the Shortcuts XPC service answered at least once this run. Connects
// lazily on the first call; a failed connect is remembered so later calls
// don't stall. Costs one XPC round trip the first time.
BOOL wq_hotdog_available(void);

NS_ASSUME_NONNULL_END

#endif /* WQHotdog_h */
