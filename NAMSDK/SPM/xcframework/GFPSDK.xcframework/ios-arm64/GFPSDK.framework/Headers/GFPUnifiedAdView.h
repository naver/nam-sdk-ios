//
//  GFPUnifiedAdView.h
//
//  NAM(Naver Ad Manager) SDK for iOS
//  Copyright 2022-present NAVER Corp.
//  Unauthorized use, modification and redistribution of this software are strongly prohibited.
//

#import <UIKit/UIKit.h>

#import "GFPUnifiedAdViewDelegate.h"
#import "GFPUnifiedAdOptions.h"

@class GFPAdParam;
@class GFPLoadResponseInfo;

NS_ASSUME_NONNULL_BEGIN

/**
 * 배너 / 네이티브(템플릿) / 네이티브 이미지형 광고를 별도 설정 없이 로드하고 즉시 렌더링하는 통합 광고 뷰.
 *
 * 내부적으로 GFPAdLoader 의 세 채널(banner, native, nativeSimple)을 모두 등록하며,
 * 네이티브 광고는 AdRenderer 모듈의 기본 템플릿으로 렌더링됩니다. (AdRenderer 탑재 필수)
 */
@interface GFPUnifiedAdView : UIView

@property (readwrite, nonatomic, weak, nullable) id <GFPUnifiedAdViewDelegate> delegate;

/**
 * 로드된 광고 타입. 로드 전에는 GFPUnifiedAdTypeNone
 */
@property (readonly, nonatomic, assign) GFPUnifiedAdType adType;

/**
 * 광고 응답 정보. 로드 완료 또는 실패 이후 조회 가능
 */
@property (readonly, nonatomic, strong, nullable) GFPLoadResponseInfo *responseInfo;

/**
 * 통합 광고 뷰 초기화.
 * @param adUnitID              광고 유닛 아이디
 * @param rootViewController    루트 뷰 컨트롤러
 * @param adParam               광고 요청에 사용할 파라미터
 */
- (instancetype)initWithUnitID:(NSString *)adUnitID
            rootViewController:(UIViewController *)rootViewController
                       adParam:(GFPAdParam *)adParam;

/**
 * 통합 광고 뷰 초기화.
 * @param adUnitID              광고 유닛 아이디
 * @param rootViewController    루트 뷰 컨트롤러
 * @param adParam               광고 요청에 사용할 파라미터
 * @param options               부가 옵션 (nil 이면 기본 동작)
 */
- (instancetype)initWithUnitID:(NSString *)adUnitID
            rootViewController:(UIViewController *)rootViewController
                       adParam:(GFPAdParam *)adParam
                       options:(nullable GFPUnifiedAdOptions *)options;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype)initWithFrame:(CGRect)frame NS_UNAVAILABLE;
- (nullable instancetype)initWithCoder:(NSCoder *)coder NS_UNAVAILABLE;

/**
 * 광고 요청. 로드된 광고 타입에 관계없이 완료 시 내부에서 즉시 렌더링됩니다.
 */
- (void)loadAd;

@end

NS_ASSUME_NONNULL_END
