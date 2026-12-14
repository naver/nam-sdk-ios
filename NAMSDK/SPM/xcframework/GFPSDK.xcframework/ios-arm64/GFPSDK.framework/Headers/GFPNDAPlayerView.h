//
//  GFPNDAPlayerView.h
//
//  NAM(Naver Ad Manager) SDK for iOS
//  Copyright 2022-present NAVER Corp.
//  Unauthorized use, modification and redistribution of this software are strongly prohibited.
//



#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <AVKit/AVKit.h>

#import "GFPNDAPlayerDelegate.h"
#import "Swift-Enum.h"

@import NaverAdsServices;

@class GFPNDAVastMediaFile;
@class GFPVideoAdQoePlayerInfo;
@class GFPError;
@class AVPlayer;
@class AVPlayerItemAccessLog;
@class AVPlayerItem;
@class GFPNDAAVPlayerView;
@class GFPNDAPlayerItemBinding;

NS_ASSUME_NONNULL_BEGIN

@interface GFPNDAPlayerView : UIView

@property (nonatomic, weak) id <GFPNDAPlayerViewDelegate> delegate;
@property (readonly, atomic, assign) GFPNDAPlayerStatus playerStatus;

@property (nonatomic, readonly, strong) GFPVideoAdQoePlayerInfo *playerInfo;

@property (nonatomic, readonly, assign) BOOL playerIsPlaying;
@property (nonatomic, readonly, assign) CGSize playerSize;

@property (nonatomic, assign) float volume;
@property (nonatomic, assign) GFPVideoAudioSettingType audioSetting; // Start 시점 전에만 결정.

//for native extension
@property (nonatomic, strong, nullable) AVPlayer *player;
@property (atomic, strong, nullable) AVPlayerItem *playerItem;
@property (nonatomic, strong, nullable) GFPNDAAVPlayerView *playerLayerView;
@property (nonatomic, assign) CMTime duration;

- (instancetype)initWithFrame:(CGRect)frame
                     mediaURL:(nonnull NSURL *)aURL
                     loudness:(GFPNASLoudnessNormalization * _Nullable)aLoudness;


- (void)start;
- (void)pause;
- (void)resume;

- (void)removePlayer;
- (void)restorePlayer;

- (void)updateExternalPlayBackWith:(BOOL)disableExternalPlayBack;
- (void)updateForwardBufferDuration:(NSTimeInterval)forwardBufferDuration;

//for native extension
- (void)changePlayerStatus:(GFPNDAPlayerStatus)playerStatus;
- (void)notifyStatusWith:(GFPNDAPlayerStatus)playerStatus;
- (void)unregisterNotification;
- (void)requestToPauseBeforeLoadWith:(BOOL)isEnable;

- (nullable GFPNDAPlayerItemBinding *)currentItemBinding;

/**
 * item 만 떼고 붙인다. 플레이어 · 재생 상태 · 플레이어 옵저버는 유지한다.
 * 이미 start 된 플레이어에 붙이면 item 옵저버를 바로 등록하고, 아니면 start 시점에 등록한다.
 */
- (void)detachPlayerItem;
- (void)attachPlayerItem:(AVPlayerItem *)item;

@end


NS_ASSUME_NONNULL_END
