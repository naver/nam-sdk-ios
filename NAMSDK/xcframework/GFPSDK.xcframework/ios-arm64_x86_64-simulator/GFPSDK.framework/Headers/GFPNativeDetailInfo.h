//
//  GFPNativeDetailInfo.h
//
//  NAM(Naver Ad Manager) SDK for iOS
//  Copyright 2022-present NAVER Corp.
//  Unauthorized use, modification and redistribution of this software are strongly prohibited.
//

  


#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import "GFPNativeAdInfoProtocol.h"
#import "GFPWaterfallList.h"
#import "GFPRichTrackingURLs.h"
#import "Swift-Enum.h"

@class GFPBackgroundOption;
@class GFPBackgroundOptionAttributes;
@class GFPNativeAIInfo;
@class GFPNativeAPIInfo;
@class GFPNativeMetaInfo;
@class GFPBadgeOption;

NS_ASSUME_NONNULL_BEGIN

typedef NSString *GFPRichExtendMediaRatioType NS_STRING_ENUM;
FOUNDATION_EXPORT NSString *const GFPRichExtendMediaRatioTypeOther;
FOUNDATION_EXPORT NSString *const GFPRichExtendMediaRatioType1_1;
FOUNDATION_EXPORT NSString *const GFPRichExtendMediaRatioType9_16;
FOUNDATION_EXPORT NSString *const GFPRichExtendMediaRatioType16_9;

@interface GFPNativeLinkInfo : NSObject

@property (nonatomic, readonly, strong) NSURL *cURL;
@property (nonatomic, readonly, strong) NSArray <NSString *> *trackerList;
@property (nonatomic, readonly, strong) NSURL *fURL;
@property (nonatomic, readonly, strong) NSDictionary *extraDict;

@property (nonatomic, readonly, strong, nullable) NSNumber *ebp;

@property (nonatomic, readonly, strong) NSURL *openURL;

+ (instancetype)dict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink;
- (instancetype)initWithDict:(NSDictionary *)aDict;

@end


@interface GFPNativeTitleInfo : NSObject <GFPNativeAdInfoLabelPresentable, GFPNativeAdInfoLinkPresentable, GFPNativeAdLabelOptionPresentable>

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink;

@end


@interface GFPNativeSizeInfo : NSObject

@property (nonatomic, readonly, assign) CGSize size;

@end


@interface GFPNativeRichInfo : NSObject

@property (readonly, nonatomic, assign) NSInteger richType;
@property (readonly, nonatomic, strong, nullable) GFPRichTrackingURLs *richTrackings;
@property (readonly, nonatomic, strong) GFPNativeLinkInfo *link;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype _Nullable)initWithDictionary:(NSDictionary *_Nullable)aDict
                                        link:(GFPNativeLinkInfo *)link NS_DESIGNATED_INITIALIZER;

- (GFPRichDetailInfo * _Nullable)propertyWithKey:(NSString *)key;
- (GFPRichDetailInfo * _Nullable)imageWithKey:(NSString *)key;
- (GFPRichDetailInfo * _Nullable)videoWithKey:(NSString *)key;
- (GFPRichDetailInfo * _Nullable)textWithKey:(NSString *)key;

@end


@interface GFPNativeExtensionInfo : NSObject

@property (nonatomic, readonly, strong, nullable) GFPNativeStyleInfo *styleInfo;
@property (nonatomic, readonly, strong, nullable) GFPNativeAIInfo *aiInfo;
@property (nonatomic, readonly, strong, nullable) GFPNativeAPIInfo *apiInfo;
@property (nonatomic, readonly, strong, nullable) GFPNativeMetaInfo *metaInfo;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype _Nullable)initWithDictionary:(NSDictionary *_Nullable)aDict
                                        link:(GFPNativeLinkInfo *)link NS_DESIGNATED_INITIALIZER;

@end

@interface GFPNativeMediaBadgeInfo : NSObject <GFPNativeAdInfoLinkPresentable>

@property (nonatomic, readonly, assign) CGFloat width;
@property (nonatomic, readonly, assign) CGFloat height;
@property (nonatomic, readonly, strong) NSString *src;
@property (nonatomic, readonly, strong) GFPNativeStyleInfo *styleInfo;
@property (nonatomic, readonly, strong) GFPNativeLinkInfo *link;
@property (nonatomic, readonly, strong) NSString *alt;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype _Nullable)initWithDictionary:(NSDictionary *_Nullable)aDict NS_DESIGNATED_INITIALIZER;

@end


@interface GFPNativeMediaExtensionInfo : NSObject

/// 응답 ext.alt 원본. 렌더러가 기본 문구를 넣어도 바뀌지 않는다 (alt 유무 판정용).
@property (nonatomic, readonly, strong) NSString *alternativeText;
/// 에셋 단위 낭독 문구 — alt 가 있으면 alt, 없으면 updateAccessibilityTextWith: 로 받은 기본 문구.
@property (nonatomic, readonly, strong, nullable) NSString *accessibilityText;
@property (nonatomic, readonly, strong, nullable) GFPNativeRichInfo *richInfo;
@property (nonatomic, readonly, assign) BOOL isExistRichAssets;

@property (nonatomic, readonly, strong) NSDictionary<NSString *, GFPNativeMediaBadgeInfo *> *badges;

/**
 * ext.style — extraImage 를 뱃지 배경 위에 그릴 때 사용 (예: 쇼핑검색 슬롯 프로모션 라벨 이미지)
 */
@property (nonatomic, readonly, strong, nullable) GFPNativeStyleInfo *styleInfo;

- (instancetype)init NS_UNAVAILABLE;
- (instancetype _Nullable)initWithDictionary:(NSDictionary *_Nullable)aDict
                                        link:(GFPNativeLinkInfo *)link NS_DESIGNATED_INITIALIZER;


- (void)updateAccessibilityTextWith:(NSString *)accessibilityText; //for renderer — alt 가 없을 때 쓸 기본 문구
- (void)removeRichInfo;

@end


@interface GFPNativeStyleBaseInfo : NSObject

/**
 * [주의] style bgColor 참고
 * - Title, Body 등의 텍스트 에셋의 경우
 *   - bgColor는 highlightBgColor를 의미한다.
 *     - ex) CTA 100%+1s 전환 색상 등
 *   - defaultBgColor는 bgColor를 의미한다.
 *     - ex) CTA 배경 색상, 쇼핑 라벨 배경 색상 등
 * - Media, Icon 등 그 외 ext.style의 경우 bgColor는 말 그대로 bgColor를 의미한다.
 *   - ex) NS 리치 광고 배경 색상 등
 */
@property (nonatomic, readonly, strong, nullable) UIColor *bgColor;
@property (nonatomic, readonly, strong, nullable) UIColor *defaultBgColor;

@property (nonatomic, readonly, strong, nullable) UIColor *textColor;

- (instancetype)initWithDict:(NSDictionary *)aDict;
- (instancetype)initWithBackgroundOptionAttributes:(GFPBackgroundOptionAttributes *)attr;

@end

@interface GFPNativeStyleSpannableInfo : NSObject

@property (nonatomic, readonly, assign) NSInteger startPos;
@property (nonatomic, readonly, assign) NSInteger endPos;
@property (nonatomic, readonly, assign) BOOL isBold;
@property (nonatomic, readonly, strong, nullable) UIColor *textColor;

- (instancetype)initWithDict:(NSDictionary *)aDict;

@end

@interface GFPNativeStyleDetailInfo : GFPNativeStyleBaseInfo

/**
 * for rich ad
 */
@property (nonatomic, readonly, assign) float alpha;
@property (nonatomic, readonly, assign) float radius;
@property (nonatomic, readonly, assign) float leftMargin;
@property (nonatomic, readonly, assign) float rightMargin;
@property (nonatomic, readonly, assign) float topMargin;
@property (nonatomic, readonly, assign) float bottomMargin;
@property (nonatomic, readonly, assign) float maxWidth;

@property (nonatomic, readonly, strong, nullable) UIColor *shadowColor;
@property (nonatomic, readonly, assign) float shadowAlpha;
@property (nonatomic, readonly, assign) float shadowX;
@property (nonatomic, readonly, assign) float shadowY;
@property (nonatomic, readonly, assign) float shadowBlur;
@property (nonatomic, readonly, assign) float shadowSpread;

@property (nonatomic, readonly, assign) NSInteger gravity;


/**
 * For Badge
 */
@property (nonatomic, readonly, strong, nullable) UIColor *borderColor;
@property (nonatomic, readonly, assign) float borderAlpha;
@property (nonatomic, readonly, strong, nullable) UIColor *badgeColor;
@property (nonatomic, readonly, assign) float bgColorAlpha;
@property (nonatomic, readonly, assign) float borderWidth;
@property (nonatomic, readonly, assign) BOOL isBold;
@property (nonatomic, readonly, strong, nullable) NSNumber *boldNumber;

/**
 * For attributeString
 */
@property (nonatomic, readonly, strong, nullable) NSArray<GFPNativeStyleSpannableInfo *> *spannableInfo;


- (instancetype)initWithDict:(NSDictionary *)aDict;
- (instancetype)initWithBackgroundOptionAttributes:(GFPBackgroundOptionAttributes *)attr;

@end

@interface GFPNativeStyleInfo : NSObject

@property (nonatomic, readonly, strong, nullable) GFPNativeStyleDetailInfo *defaultColor;
@property (nonatomic, readonly, strong, nullable) GFPNativeStyleDetailInfo *darkColor;
@property (nonatomic, readonly, strong, nullable) GFPNativeStyleInfo *richStyleInfo;

- (instancetype)initWithDict:(NSDictionary *)aDict;
- (instancetype)initWithBackgroundOption:(GFPBackgroundOption *)option;

@end

@interface GFPNativeAIInfo: NSObject

@property (nonatomic, readonly, assign) BOOL generatedText;
@property (nonatomic, readonly, assign) BOOL generatedMedia;

@property (nonatomic, readonly, strong, nullable) NSString *curl;

@property (nonatomic, readonly, assign) BOOL isGeneratedByAI;

- (instancetype)initWithDict:(NSDictionary *)aDict;

@end

@interface GFPNativeAPIInfo : NSObject
@property (nonatomic, readonly, strong, nullable) NSString *shopping;
- (instancetype)initWithDict:(NSDictionary *)aDict;
@end

//ext.meta.shopping — 쇼핑 개인화 매칭용 메타 (mallPid 등)
@interface GFPNativeShoppingMetaInfo : NSObject
@property (nonatomic, readonly, strong, nullable) NSString *mallPId;
- (instancetype)initWithDict:(NSDictionary *)aDict;
@end

//ext.meta — 도메인별 메타 네임스페이스
@interface GFPNativeMetaInfo : NSObject
@property (nonatomic, readonly, strong, nullable) GFPNativeShoppingMetaInfo *shopping;
- (instancetype)initWithDict:(NSDictionary *)aDict;
@end


@interface GFPNativeMediaInfo : NSObject <GFPNativeAdInfoLinkPresentable, GFPNativeAdInfoSourcePresentable, GFPNativeAdInfoSource, GFPNativeAdInfoMediaExtPresentable>

@property (nonatomic, readonly, assign) GFPNativeAdMediaType type;
@property (nonatomic, readonly, assign, getter=isVideo) BOOL video;

@property (nonatomic, readonly, assign) BOOL isRichMedia;
@property (nonatomic, readonly, assign) BOOL isExistRichAssets;

@property (nonatomic, readonly, strong) NSURL *source;
@property (nonatomic, readonly, strong) NSString *body;
@property (nonatomic, readonly, strong) NSURL *tsource;

@property (nonatomic, readonly, assign) CGSize size;
@property (nonatomic, readonly, assign) CGFloat ratio;

@property (nonatomic, readonly, assign) BOOL isValid;

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink isPredownload:(BOOL)isPredownload;

@end


@interface GFPNativeBodyInfo : NSObject <GFPNativeAdInfoLabelPresentable, GFPNativeAdInfoLinkPresentable, GFPNativeAdLabelOptionPresentable>

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink;

@end


@interface GFPNativeIconInfo : NSObject <GFPNativeAdInfoLinkPresentable, GFPNativeAdInfoSourcePresentable, GFPNativeAdInfoSource, GFPNativeAdInfoMediaExtPresentable>

@property (nonatomic, readonly, strong) NSURL *source;
@property (nonatomic, readonly, assign) CGSize size;

@property (nonatomic, readonly, assign) BOOL isValid;

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink isPredownload:(BOOL)isPredownload;

@end


@interface GFPNativeSponsorInfo : NSObject <GFPNativeAdInfoLabelPresentable, GFPNativeAdInfoLinkPresentable, GFPNativeAdLabelOptionPresentable>

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink;

@end


@interface GFPNativeBadgeInfo : NSObject <GFPNativeAdInfoLabelPresentable>

- (instancetype)initWithDict:(NSDictionary *)aDict;

@end


@interface GFPNativeCTAInfo : NSObject <GFPNativeAdInfoLabelPresentable, GFPNativeAdInfoLinkPresentable, GFPNativeAdLabelOptionPresentable>

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink;

@end


@interface GFPNativeNoticeInfo : NSObject <GFPNativeAdInfoLabelPresentable, GFPNativeAdInfoLinkPresentable, GFPNativeAdLabelOptionPresentable>

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink;

@end


@interface GFPNativeExtraTextInfo : NSObject <GFPNativeAdInfoLabelPresentable, GFPNativeAdInfoLinkPresentable, GFPNativeAdLabelOptionPresentable>

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink;

@end

@interface GFPNativeExtraImageInfo : NSObject <GFPNativeAdInfoLinkPresentable, GFPNativeAdInfoSourcePresentable, GFPNativeAdInfoSource, GFPNativeAdInfoMediaExtPresentable>

@property (nonatomic, readonly, strong) NSURL *source;
@property (nonatomic, readonly, assign) CGSize size;

@property (nonatomic, readonly, assign) BOOL isValid;

@property (nonatomic, weak) UIImage *image; //for renderer

- (instancetype)initWithDict:(NSDictionary *)aDict link:(GFPNativeLinkInfo *)aLink isPredownload:(BOOL)isPredownload;

/**
 * ext.style 기반 뱃지 옵션. style 이 없으면 nil.
 */
- (GFPBadgeOption * _Nullable)badgeOptionWith:(BOOL)isDarkMode;

@end





NS_ASSUME_NONNULL_END
