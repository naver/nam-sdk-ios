//
//  GFPNDAPlayerItemBinding.h
//
//  NAM(Naver Ad Manager) SDK for iOS
//  Copyright 2022-present NAVER Corp.
//  Unauthorized use, modification and redistribution of this software are strongly prohibited.
//

#import <Foundation/Foundation.h>
#import <AVFoundation/AVFoundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef void (^GFPNDAPlayerItemKeyPathHandler)(AVPlayerItem *item, NSDictionary<NSKeyValueChangeKey, id> *change);
typedef void (^GFPNDAPlayerItemNotificationHandler)(NSNotification *notification);

@interface GFPNDAPlayerItemBinding : NSObject

@property (nonatomic, readonly, strong) AVPlayerItem *item;
@property (nonatomic, readonly, assign) BOOL isValid;

- (instancetype)initWithItem:(AVPlayerItem *)item NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;

- (void)observeKeyPath:(NSString *)keyPath
               options:(NSKeyValueObservingOptions)options
               handler:(GFPNDAPlayerItemKeyPathHandler)handler;

- (void)observeNotification:(NSNotificationName)name
                    handler:(GFPNDAPlayerItemNotificationHandler)handler;

- (void)addCleanup:(dispatch_block_t)cleanup;

- (void)invalidate;

@end

NS_ASSUME_NONNULL_END
