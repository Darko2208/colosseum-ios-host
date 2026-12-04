#pragma once

#import <QuartzCore/QuartzCore.h>
#import <UIKit/UIKit.h>

#include "SunPadInputState.h"
#import "SunPadSettings.h"

NS_ASSUME_NONNULL_BEGIN

/* Hosts the ModernGekko / Dolphin-derived compatibility runtime inside the
 * SunPad iOS/iPadOS app. Owns the game thread, the CAMetalLayer render
 * surface handed to the Metal video backend, and the pipe-input bridge. */
@interface SunPadCoreHost : NSObject

- (instancetype)initWithLayer:(CAMetalLayer *)layer NS_DESIGNATED_INITIALIZER;
- (instancetype)init NS_UNAVAILABLE;

/* Boots the game on a background thread. Returns immediately; the game runs
 * until -stop is called. Reports errors through onError. */
- (void)startWithGameRoot:(NSString *)gameRoot
            discImagePath:(NSString *)discImagePath
              modulePath:(NSString *)modulePath
              userDirectory:(NSString *)userDirectory
                  onError:(void (^)(NSString *message))onError;

- (void)stop;

/* Pauses/resumes emulation around iOS lifecycle and audio interruptions.
 * Resume also reactivates the app's AVAudioSession. */
- (void)pauseRuntimeForSystemEvent;
- (void)resumeRuntimeAfterSystemEvent;

/* Stops the current runtime (if any) and boots the game at gameRoot with the
 * given module. Used after an imported image is extracted. */
- (void)restartWithGameRoot:(NSString *)gameRoot
               discImagePath:(NSString *)discImagePath
                 modulePath:(NSString *)modulePath;

/* Publishes the normalized input snapshot to the game through the pipe
 * device. Safe to call from any thread at ~60 Hz. */
- (void)publishInput:(SunPadInputState)input;

/* Applies the render-resolution scale (1 = native GameCube EFB, 2..4 = scale)
 * to the running runtime. Safe to call from any thread. */
- (void)setRenderScale:(NSInteger)scale;
/* Live image-quality and speed options (see SunPadSettings). */
- (void)setEmulationSpeed:(float)speed;
- (void)setAntiAliasingSamples:(NSInteger)samples;
- (void)setSharpTextureFiltering:(BOOL)enabled;

/* Cheats from Documents/Cheats/GC6P01.ini (plus Dolphin's bundled game ini),
 * without the menu-owned Widescreen/60 FPS codes. Entries: @"name", @"enabled". */
- (NSArray<NSDictionary<NSString *, id> *> *)availableCheats;
/* Persists one cheat's state in the cheat file and applies it to the running
 * game. Turning a code off stops it; memory it already changed stays changed. */
- (void)setCheatNamed:(NSString *)name enabled:(BOOL)enabled;

/* Records that a changed output aspect ratio will apply on the next launch.
 * The boot-time GMSE01 widescreen code cannot be safely removed live. */
- (void)setAspectRatioMode:(SunPadAspectRatioMode)mode;

/* Current emulated FPS from the runtime (0 if not booted). */
- (double)currentFPS;

/* Emulation speed ratio relative to real time (1.0 = full speed). */
- (double)currentSpeed;

/* Video-interface updates per second, useful when FPS alone looks healthy. */
- (double)currentVPS;

/* The profile actually selected for this runtime, independent of a setting
 * changed after launch. */
- (NSString *)currentPerformanceProfile;

/* Render scale actually applied to this runtime, independent of a stored
 * setting or a controlled launch override. */
- (NSInteger)currentRenderScale;

/* Internal (EFB) render resolution, e.g. "640x528". */
- (NSString *)efbResolution;

/* Bounded, privacy-safe runtime and graphics state for a user-generated
 * diagnostic report. */
- (NSString *)diagnosticSummary;

@property(nonatomic, readonly, getter=isRunning) BOOL running;

@end

NS_ASSUME_NONNULL_END
