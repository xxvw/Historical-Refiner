#include "compute/Backend.hpp"

#import <Foundation/Foundation.h>
#import <Metal/Metal.h>

namespace historical_refiner {

bool isMetalGpuAvailable() {
    @autoreleasepool {
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        return device != nil;
    }
}

std::string metalGpuName() {
    @autoreleasepool {
        id<MTLDevice> device = MTLCreateSystemDefaultDevice();
        if (device == nil) {
            return "";
        }
        return std::string([[device name] UTF8String]);
    }
}

} // namespace historical_refiner
