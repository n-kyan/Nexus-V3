#include "texture_loader.h"

#import <ImageIO/ImageIO.h>
#import <CoreGraphics/CoreGraphics.h>
#import <Foundation/Foundation.h>
#include <mach-o/dyld.h>

#include <climits>
#include <cstdio>
#include <string>
#include <vector>

// Keeps the texture alive for the process lifetime; only one background
// texture is loaded at a time for now.
static id<MTLTexture> s_backgroundTexture;

// Resolves an asset path relative to the repo root rather than the process's
// current working directory, so it loads correctly whether launched as
// `./build/Nexus` from the repo root or `./Nexus` from inside build/.
// Assumes the standard layout from CLAUDE.md: the executable lives directly
// in a `build/` directory one level under the repo root.
static std::string ResolveAssetPath(const char* relative_path) {
    char exe_path[PATH_MAX];
    uint32_t size = sizeof(exe_path);
    char real_path[PATH_MAX];
    if (_NSGetExecutablePath(exe_path, &size) != 0 || !realpath(exe_path, real_path))
        return relative_path;

    std::string exe_dir(real_path);
    exe_dir = exe_dir.substr(0, exe_dir.find_last_of('/'));            // .../build
    std::string project_root = exe_dir.substr(0, exe_dir.find_last_of('/')); // repo root
    return project_root + "/" + relative_path;
}

ImTextureID LoadBackgroundTexture(id<MTLDevice> device, const char* path, int* out_width, int* out_height) {
    *out_width = 0;
    *out_height = 0;

    std::string resolved_path = ResolveAssetPath(path);
    NSString* nsPath = [NSString stringWithUTF8String:resolved_path.c_str()];
    NSURL* url = [NSURL fileURLWithPath:nsPath];
    CGImageSourceRef source = CGImageSourceCreateWithURL((__bridge CFURLRef)url, nullptr);
    if (!source) {
        fprintf(stderr, "LoadBackgroundTexture: failed to open '%s'\n", resolved_path.c_str());
        return ImTextureID_Invalid;
    }

    CGImageRef image = CGImageSourceCreateImageAtIndex(source, 0, nullptr);
    CFRelease(source);
    if (!image) {
        fprintf(stderr, "LoadBackgroundTexture: failed to decode '%s'\n", resolved_path.c_str());
        return ImTextureID_Invalid;
    }

    size_t width = CGImageGetWidth(image);
    size_t height = CGImageGetHeight(image);

    std::vector<uint8_t> pixels(width * height * 4);
    CGColorSpaceRef colorSpace = CGColorSpaceCreateDeviceRGB();
    CGContextRef context = CGBitmapContextCreate(pixels.data(), width, height, 8, width * 4,
        colorSpace, kCGImageAlphaPremultipliedLast | kCGBitmapByteOrderDefault);
    CGColorSpaceRelease(colorSpace);
    CGContextDrawImage(context, CGRectMake(0, 0, width, height), image);
    CGContextRelease(context);
    CGImageRelease(image);

    MTLTextureDescriptor* desc = [MTLTextureDescriptor texture2DDescriptorWithPixelFormat:MTLPixelFormatRGBA8Unorm
                                                                                      width:width
                                                                                     height:height
                                                                                  mipmapped:NO];
    desc.usage = MTLTextureUsageShaderRead;
    id<MTLTexture> texture = [device newTextureWithDescriptor:desc];
    [texture replaceRegion:MTLRegionMake2D(0, 0, width, height) mipmapLevel:0 withBytes:pixels.data() bytesPerRow:width * 4];

    s_backgroundTexture = texture;
    *out_width = (int)width;
    *out_height = (int)height;
    return (ImTextureID)(intptr_t)texture;
}
