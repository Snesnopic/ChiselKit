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

typedef NS_ENUM(NSInteger, ChiselFileCategory) {
    ChiselFileCategoryArchive,
    ChiselFileCategoryAudio,
    ChiselFileCategoryDatabase,
    ChiselFileCategoryDocument,
    ChiselFileCategoryFont,
    ChiselFileCategoryImage,
    ChiselFileCategoryScientific,
    ChiselFileCategoryVideo,
    ChiselFileCategoryUnknown,
};

@interface ChiselWrapper : NSObject

@property (nonatomic, copy, nullable) void (^onAnalyzeStart)(NSString *path);
@property (nonatomic, copy, nullable) void (^onAnalyzeComplete)(NSString *path, BOOL extracted, NSInteger numChildren, uint64_t size, uint64_t contentsSize, NSString * _Nullable parentContainer);
@property (nonatomic, copy, nullable) void (^onFinalizeStart)(NSString *path);
@property (nonatomic, copy, nullable) void (^onStart)(NSString *path, NSString * _Nullable parentContainer, BOOL isContainer);
@property (nonatomic, copy, nullable) void (^onFinish)(NSString *path, uint64_t sizeBefore, uint64_t sizeAfter, BOOL replaced, NSString * _Nullable parentContainer, BOOL isContainer);
@property (nonatomic, copy, nullable) void (^onError)(NSString *path, NSString *error, NSString * _Nullable parentContainer, BOOL isContainer);
@property (nonatomic, copy, nullable) void (^onSkipped)(NSString *path, ChiselSkipReason reason, BOOL isUnsupported, NSString *message, NSString * _Nullable parentContainer, BOOL isContainer);
@property (nonatomic, copy, nullable) void (^onLog)(NSString *tag, NSString *message, NSString *level);

- (void)setOptionsWithIterations:(uint32_t)iterations
                 iterationsLarge:(uint32_t)iterationsLarge
                preserveMetadata:(BOOL)preserveMetadata
                 verifyChecksums:(BOOL)verifyChecksums
                 breakSignatures:(BOOL)breakSignatures
                   copyUnchanged:(BOOL)copyUnchanged
                 progressiveJpeg:(BOOL)progressiveJpeg
                  exhaustiveFlac:(BOOL)exhaustiveFlac
            keepModificationTime:(BOOL)keepModificationTime
                          useGpu:(BOOL)useGpu
                formatIterations:(NSDictionary<NSString *, NSNumber *> *)formatIterations
           formatIterationsLarge:(NSDictionary<NSString *, NSNumber *> *)formatIterationsLarge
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
+ (ChiselFileCategory)categoryForExtension:(NSString *)fileExtension;
+ (BOOL)isSkippedFolder:(NSString *)folderPath;
+ (NSArray<NSString *> *)zopfliFormats;
+ (nullable NSString *)gpuDeviceName;
@end

NS_ASSUME_NONNULL_END

#endif /* ChiselWrapper_h */
