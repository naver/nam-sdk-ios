//
//  GFPUnifiedAdOptions.h
//
//  NAM(Naver Ad Manager) SDK for iOS
//  Copyright 2022-present NAVER Corp.
//  Unauthorized use, modification and redistribution of this software are strongly prohibited.
//

#import <Foundation/Foundation.h>

#import "Swift-Enum.h"

@class GFPOMFriendlyObstruction;

NS_ASSUME_NONNULL_BEGIN

/**
 * GFPUnifiedAdView 부가 옵션.
 * 설정하지 않은 항목은 SDK 기본 동작을 따릅니다.
 */
@interface GFPUnifiedAdOptions : NSObject

/**
 * 광고 스타일 (라이트/다크). 미설정 시 전역 설정(GFPAdConfiguration)을 따릅니다.
 * 네이버 광고에서 제공하는 광고에 한해 동작합니다.
 */
@property (readwrite, nonatomic, assign) GFPAdInterfaceStyle adInterfaceStyle;

/**
 * OMSDK를 측정하는 광고의 friendlyObstruction을 설정합니다. (Optional)
 * 광고 뷰 위에 매체 자체 UI를 겹쳐 올리는 경우 뷰어빌리티 측정에서 제외할 뷰를 전달합니다.
 */
@property (readwrite, nonatomic, strong, nullable) NSArray <GFPOMFriendlyObstruction *> *omFriendlyObstructions;

@end

NS_ASSUME_NONNULL_END
