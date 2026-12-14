//
//  GFPNDABannerView+GLAD.h
//
//  NAM(Naver Ad Manager) SDK for iOS
//  Copyright 2022-present NAVER Corp.
//  Unauthorized use, modification and redistribution of this software are strongly prohibited.
//


#import <Foundation/Foundation.h>
#import "GFPNDABannerView.h"
#import "GFPSchemeCommand.h"

NS_ASSUME_NONNULL_BEGIN

@interface GFPNDABannerView (GLAD)

// bridge.js
- (void)notifyGladReadyEvent;
- (void)updateFluidWidthSupported;
- (void)notifyHostMetaChanged;
- (void)notifySizeChanged;

/// notifySizeChanged 페이로드({x, y, width, height}). 좌표는 소수점 반올림한 정수.
+ (NSDictionary<NSString *, NSNumber *> *)sizeChangedInfoWith:(CGRect)rect;
- (void)handleGLADSchemeWith:(GFPSchemeComponent *)component;

// admute.js
- (void)registerAdMuteEvent;
- (void)updateAdMuteTheme;

@end

NS_ASSUME_NONNULL_END
