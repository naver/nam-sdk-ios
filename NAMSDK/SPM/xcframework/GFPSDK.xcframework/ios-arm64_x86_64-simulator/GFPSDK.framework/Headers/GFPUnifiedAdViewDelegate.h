//
//  GFPUnifiedAdViewDelegate.h
//
//  NAM(Naver Ad Manager) SDK for iOS
//  Copyright 2022-present NAVER Corp.
//  Unauthorized use, modification and redistribution of this software are strongly prohibited.
//

#import <UIKit/UIKit.h>

@class GFPUnifiedAdView;
@class GFPError;
@class GFPLoadResponseInfo;

NS_ASSUME_NONNULL_BEGIN

/**
 * GFPUnifiedAdView 에 로드된 광고 타입.
 */
typedef NS_ENUM(NSInteger, GFPUnifiedAdType) {
    /// 로드 전 또는 로드 실패 상태
    GFPUnifiedAdTypeNone = 0,
    /// 배너 광고 (GFPBannerView)
    GFPUnifiedAdTypeBanner,
    /// 네이티브 광고 (템플릿 렌더링)
    GFPUnifiedAdTypeNative,
    /// 네이티브 이미지형 광고 (Native Simple)
    GFPUnifiedAdTypeNativeSimple,
};

@protocol GFPUnifiedAdViewDelegate <NSObject>
@optional

/**
 * 광고가 성공적으로 로드되어 렌더링 준비가 완료된 경우 호출됩니다.
 * 로드된 광고 타입은 adView.adType 으로 확인할 수 있습니다.
 * @param adView 통합 광고 뷰
 */
- (void)unifiedAdViewDidLoad:(GFPUnifiedAdView *)adView;

/**
 * 광고 로드 또는 렌더링에 실패한 경우 호출됩니다.
 * @param adView 통합 광고 뷰
 * @param error 에러내용
 * @param responseInfo 광고 응답 정보객체
 */
- (void)unifiedAdView:(GFPUnifiedAdView *)adView didFailWithError:(GFPError *)error responseInfo:(nullable GFPLoadResponseInfo *)responseInfo;

/**
 * 광고가 렌더링될 때 호출됩니다. (rendered impression)
 * @param adView 통합 광고 뷰
 */
- (void)unifiedAdViewWasRendered:(GFPUnifiedAdView *)adView;

/**
 * 광고가 사용자에게 보여진 경우 호출됩니다. (viewable impression)
 * @param adView 통합 광고 뷰
 */
- (void)unifiedAdViewWasSeen:(GFPUnifiedAdView *)adView;

/**
 * 광고 클릭 시 호출됩니다.
 * @param adView 통합 광고 뷰
 */
- (void)unifiedAdViewWasClicked:(GFPUnifiedAdView *)adView;

/**
 * 광고 뮤트 시 호출됩니다.
 * @param adView 통합 광고 뷰
 */
- (void)unifiedAdViewWasMuted:(GFPUnifiedAdView *)adView;

/**
 * 렌더링된 광고 사이즈가 확정되거나 변경될 때 호출됩니다.
 * @param adView 통합 광고 뷰
 * @param size 변경된 사이즈
 */
- (void)unifiedAdView:(GFPUnifiedAdView *)adView didChangeSize:(CGSize)size;

@end

NS_ASSUME_NONNULL_END
