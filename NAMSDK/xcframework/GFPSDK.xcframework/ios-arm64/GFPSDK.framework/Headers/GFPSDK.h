//
//  GFPSDK.h
//
//  NAM(Naver Ad Manager) SDK for iOS
//  Copyright 2022-present NAVER Corp.
//  Unauthorized use, modification and redistribution of this software are strongly prohibited.
//

#import <UIKit/UIKit.h>

//! Project version number for GFPSDK.
FOUNDATION_EXPORT double GFPSDKVersionNumber;

//! Project version string for GFPSDK.
FOUNDATION_EXPORT const unsigned char GFPSDKVersionString[];

// In this header, you should import all the public headers of your framework using statements like #import <GFPSDK/PublicHeader.h>

#import <GFPSDK/GFPAdParam.h>
#import <GFPSDK/GFPMagnitePrebidAdParam.h>
#import <GFPSDK/GFPUserParam.h>
#import <GFPSDK/GFPAPSAdParam.h>
#import <GFPSDK/GFPContentInfo.h>
#import <GFPSDK/GFPExternalId.h>
#import <GFPSDK/GFPAdManager.h>
#import <GFPSDK/GFPBannerView.h>
#import <GFPSDK/GFPBannerViewDelegate.h>
#import <GFPSDK/GFPBannerAdSize.h>
#import <GFPSDK/GFPNativeAdRenderingSetting.h>
#import <GFPSDK/GFPNativeAd.h>
#import <GFPSDK/GFPNativeAdDelegate.h>
#import <GFPSDK/GFPNativeAdView.h>
#import <GFPSDK/GFPMediaView.h>
#import <GFPSDK/GFPDecorationView.h>
#import <GFPSDK/GFPVideoAdQoeInfo.h>
#import <GFPSDK/GFPVideoAdQoeDelegate.h>
#import <GFPSDK/GFPAdConfiguration.h>
#import <GFPSDK/GFPAudioSessionManager.h>
#import <GFPSDK/GFPMRAIDSupportSetting.h>
#import <GFPSDK/GFPUserInterestDelegate.h>
#import <GFPSDK/GFPVideoOptions.h>
#import <GFPSDK/GFPLanguageUtils.h>
#import <GFPSDK/GFPNativeTemplateOptions.h>

#import <GFPSDK/GFPVideoAdScheduleManager.h>
#import <GFPSDK/GFPVideoAdScheduleManagerDelegate.h>
#import <GFPSDK/GFPVideoAdBreak.h>
#import <GFPSDK/GFPAdScheduleParam.h>
#import <GFPSDK/GFPAdvertiseParams.h>
#import <GFPSDK/GFPVideoAdInfo.h>

#import <GFPSDK/GFPRemindAd.h>

#import <GFPSDK/GFPAdBannerOptions.h>
#import <GFPSDK/GFPAdLoader.h>
#import <GFPSDK/GFPAdLoaderDelegate.h>

#import <GFPSDK/GFPUnifiedAdView.h>
#import <GFPSDK/GFPUnifiedAdViewDelegate.h>
#import <GFPSDK/GFPUnifiedAdOptions.h>

#import <GFPSDK/GFPInterstitialAdAdapting.h>
#import <GFPSDK/GFPBannerAdapting.h>
#import <GFPSDK/GFPInterstitialAdManager.h>
#import <GFPSDK/GFPVideoSchedule.h>
#import <GFPSDK/GFPRewardedAdProviding.h>
#import <GFPSDK/GFPNativeProviding.h>
#import <GFPSDK/GFPInterstitialAdProviding.h>
#import <GFPSDK/GFPVideoProviding.h>
#import <GFPSDK/GFPRewardedAdManagerDelegate.h>
#import <GFPSDK/GFPAdAdaptorParam.h>
#import <GFPSDK/GFPNativeAdaptorDelegate.h>
#import <GFPSDK/GFPInterstitialAd.h>
#import <GFPSDK/GFPProviding.h>
#import <GFPSDK/GFPNonLinearAdView.h>
#import <GFPSDK/GFPVideoAdaptorDelegate.h>
#import <GFPSDK/GFPReward.h>
#import <GFPSDK/GFPRewardedAdAdapting.h>
#import <GFPSDK/GFPInterstitialAdDelegate.h>
#import <GFPSDK/GFPVideoAdaptorQoeDelegate.h>
#import <GFPSDK/GFPNonLinearContainer.h>
#import <GFPSDK/GFPRewardedAdManager.h>
#import <GFPSDK/GFPInterstitialAdManagerDelegate.h>
#import <GFPSDK/GFPVideoCastingView.h>
#import <GFPSDK/GFPCombinedAdapting.h>
#import <GFPSDK/GFPBannerProviding.h>
#import <GFPSDK/GFPNonLinearFactory.h>
#import <GFPSDK/GFPNativeSimpleAdView.h>
#import <GFPSDK/GFPRewardedAd.h>
#import <GFPSDK/GFPNativeAdapting.h>
#import <GFPSDK/GFPAdAdapting.h>
#import <GFPSDK/GFPRewardedAdDelegate.h>
#import <GFPSDK/GFPProvider.h>
#import <GFPSDK/GFPBannerAdaptorDelegate.h>
#import <GFPSDK/GFPRewardedAdAdaptorDelegate.h>
#import <GFPSDK/GFPCombinedProviding.h>
#import <GFPSDK/GFPVideoAdapting.h>
#import <GFPSDK/GFPAdAdaptor.h>
#import <GFPSDK/GFPAdDedupeManager.h>
#import <GFPSDK/GFPVideoController.h>
#import <GFPSDK/GFPVideoEventDelegate.h>

#import <GFPSDK/GFPInterstitialAdAdaptorDelegate.h>

#import <GFPSDK/GFPConfigDictionaryConverter.h>
#import <GFPSDK/GFPNativeViewUtils.h>
#import <GFPSDK/GFPErrorUtils.h>
#import <GFPSDK/GFPClickLandingUtil.h>
#import <GFPSDK/GFPLoadResponseInfo.h>
#import <GFPSDK/GFPS2SAdClickDelegate.h>


#import <GFPSDK/GFPExtraRequestParam.h>
#import <GFPSDK/GFPProviderRequestInfo.h>
#import <GFPSDK/GFPNativeContext.h>
#import <GFPSDK/GFPBannerContext.h>
#import <GFPSDK/GFPRewardedAdContext.h>
#import <GFPSDK/GFPInterstitialAdContext.h>
#import <GFPSDK/GFPVideoContext.h>

#import <GFPSDK/GFPContext.h>
#import <GFPSDK/GFPWaterfallList.h>


#import <GFPSDK/GFPEvent.h>
#import <GFPSDK/GFPLoadEvent.h>
#import <GFPSDK/GFPStartEvent.h>
#import <GFPSDK/GFPEventExtraInfo.h>
#import <GFPSDK/GFPEventReporter.h>
#import <GFPSDK/GFPCoreConfig.h>
#import <GFPSDK/GFPCachedAdParam.h>
#import <GFPSDK/GFPImpressionTracker.h>
#import <GFPSDK/GFPErrorEventInfo.h>
#import <GFPSDK/GFPAPIRequest.h>
#import <GFPSDK/GFPAPIQueryItems.h>
#import <GFPSDK/GFPURLSession.h>
#import <GFPSDK/GFPAdAttachmentInfo.h>
#import <GFPSDK/GFPVideoAdManager.h>

#import <GFPSDK/GFPRewardedAdManager+WFPreload.h>
#import <GFPSDK/GFPVideoAdManager+WFPreload.h>
#import <GFPSDK/GFPInterstitialAdManager+WFPreload.h>
#import <GFPSDK/GFPAdLoader+WFPreload.h>
#import <GFPSDK/GFPBannerView+WFPreload.h>

#import <GFPSDK/GFPAdMetaData.h>
#import <GFPSDK/GFPInterfaceUtils.h>

#import <GFPSDK/GFPAdCacheManager.h>
#import <GFPSDK/GFPAdCacheOptions.h>

//For internal
#import <GFPSDK/Swift-Enum.h>

#import <GFPSDK/GFPExceptionUtils.h>

#import <GFPSDK/GFPNativeAdInfoProtocol.h>
#import <GFPSDK/GFPNativeDetailInfo.h>

#import <GFPSDK/GFPEventReportDelegate.h>
#import <GFPSDK/GFPAdChoicesData.h>

#import <GFPSDK/GFPPlaceholderHandler.h>

// Location Logger
#import <GFPSDK/GFPLocationLogger.h>
#import <GFPSDK/GFPLocationConfiguration.h>
#import <GFPSDK/GFPLocationData.h>

// InHouse (for spm)
#import <GFPSDK/GFPAdConfiguration+InHouse.h>
#import <GFPSDK/GFPAdLoader+InHouse.h>
#import <GFPSDK/GFPInterstitialAdManager+InHouse.h>
#import <GFPSDK/GFPNativeAd+InHouse.h>
#import <GFPSDK/GFPNativeAdRenderingSetting+InHouse.h>
#import <GFPSDK/GFPRewardedAdManager+InHouse.h>
#import <GFPSDK/GFPVideoAdManager+InHouse.h>
#import <GFPSDK/GFPVideoAdScheduleManager+InHouse.h>
