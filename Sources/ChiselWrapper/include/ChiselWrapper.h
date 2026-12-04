#ifndef ChiselWrapper_h
#define ChiselWrapper_h

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

typedef NS_ENUM(NSInteger, ChiselSkipReason) {
    ChiselSkipReasonJunk,
    ChiselSkipReasonEmpty,
    ChiselSkipReasonUnsupported,
    ChiselSkipReasonSigned,
    ChiselSkipReasonNestingTooDeep,
    ChiselSkipReasonNothingToDo,
    ChiselSkipReasonNoImprovement,
    ChiselSkipReasonInterrupted,
    ChiselSkipReasonReadOnly,
    ChiselSkipReasonChangedDuringRun,
};

@interface ChiselArchiveNode : NSObject
@property (nonatomic, copy) NSString *name;
@property (nonatomic, copy) NSString *mimeType;
@property (nonatomic, assign) uint64_t size;
@property (nonatomic, strong, nullable) NSArray<ChiselArchiveNode *> *children;
@end

@interface ChiselWrapper : NSObject

@property (nonatomic, copy, nullable) void (^onAnalyzeStart)(NSString *path);
@property (nonatomic, copy, nullable) void (^onAnalyzeComplete)(NSString *path, BOOL extracted, NSInteger numChildren, NSString * _Nullable parentContainer);
@property (nonatomic, copy, nullable) void (^onFinalizeStart)(NSString *path);
@property (nonatomic, copy, nullable) void (^onStart)(NSString *path, NSString * _Nullable parentContainer, BOOL isContainer);
@property (nonatomic, copy, nullable) void (^onFinish)(NSString *path, uint64_t sizeBefore, uint64_t sizeAfter, BOOL replaced, NSString * _Nullable parentContainer, BOOL isContainer);
@property (nonatomic, copy, nullable) void (^onError)(NSString *path, NSString *error, NSString * _Nullable parentContainer, BOOL isContainer);
@property (nonatomic, copy, nullable) void (^onSkipped)(NSString *path, ChiselSkipReason reason, NSString *message, NSString * _Nullable parentContainer, BOOL isContainer);
@property (nonatomic, copy, nullable) void (^onLog)(NSString *tag, NSString *message, NSString *level);

- (void)setOptionsWithIterations:(uint32_t)iterations
                 iterationsLarge:(uint32_t)iterationsLarge
                preserveMetadata:(BOOL)preserveMetadata
                 verifyChecksums:(BOOL)verifyChecksums
                 breakSignatures:(BOOL)breakSignatures
                   copyUnchanged:(BOOL)copyUnchanged
                 progressiveJpeg:(BOOL)progressiveJpeg
                  exhaustiveFlac:(BOOL)exhaustiveFlac
                          dryRun:(BOOL)dryRun
                         threads:(uint32_t)threads
                 outputDirectory:(nullable NSString *)outputDirectory;

- (void)recompressFiles:(NSArray<NSString *> *)filePaths;
- (void)stop;

- (NSString *)detectMimeType:(NSString *)filePath;
- (NSString *)version;
- (BOOL)isCompatible:(NSString *)filePath;
- (NSArray<NSString *> *)supportedExtensions;
- (NSArray<NSString *> *)supportedMimeTypes;
@end

NS_ASSUME_NONNULL_END

#endif /* ChiselWrapper_h */
