// swift-tools-version: 6.0
// The swift-tools-version declares the minimum version of Swift required to build this package.

import PackageDescription

let package = Package(
    name: "GFPSDK",

    platforms: [
        .iOS(.v15),
    ],
    products: [
        .library(
            name: "GFPSDK",
            type: .static,
            targets: ["GFPSDKCore", "GFPSDKAdRenderer_Resource", "GFPSDKMediationNDA_Resource", "GFPSDKMediationNDAVideo_Resource"]
        ),
    ],
    dependencies: [
        .package(url: "https://github.com/naver/nas-sdk-ios.git", .upToNextMinor(from: "1.6.2"))
    ],
    targets: [
        // core
        .binaryTarget(
            name: "GFPSDKCore_Binary",
            path: "NAMSDK/SPM/xcframework/GFPSDK.xcframework"
        ),
        .binaryTarget (
            name: "GFPSDKOMSDK_Binary",
            path: "NAMSDK/xcframework/libraries/OMSDK_Navercorp.xcframework"
        ),
        .target(
            name: "GFPSDKCore",
            dependencies: [
                "GFPSDKCore_Binary",
                "GFPSDKOMSDK_Binary",
                .product(name: "NaverAdsServices", package: "nas-sdk-ios")
            ],
            path: "NAMSDK/SPM/Sources/Core",
            resources: [
                .process("../../../resourcebundle/GFPSDKResource.bundle"),
                .process("../../../xcframework/GFPSDK.xcframework/ios-arm64/GFPSDK.framework/PrivacyInfo.xcprivacy")
            ]
        ),
        .target(
            name: "GFPSDKAdRenderer_Resource",
            path: "NAMSDK/SPM/Sources/AdRenderer",
            resources: [
                .process("../../../resourcebundle/GFPSDKRendererResource.bundle")
            ]
        ),
        .target(
            name: "GFPSDKMediationNDA_Resource",
            path: "NAMSDK/SPM/Sources/MediationNDA",
            resources: [
                .process("../../../resourcebundle/GFPNDAMraidResource.bundle"),
                .process("../../../resourcebundle/GFPNDANativeResource.bundle")
            ]
        ),
        .target(
            name: "GFPSDKMediationNDAVideo_Resource",
            path: "NAMSDK/SPM/Sources/MediationNDAVideo",
            resources: [
                .process("../../../resourcebundle/GFPNDAVideoResource.bundle"),
                .process("../../../resourcebundle/GFPNDANativeResource.bundle")
            ]
        ),
        
        // Test
        .testTarget(
            name: "GFPSDKTests",
            dependencies: ["GFPSDKCore", "GFPSDKAdRenderer_Resource", "GFPSDKMediationNDA_Resource", "GFPSDKMediationNDAVideo_Resource"],
            path: "NAMSDK/SPM/Tests"
        )
    ]
)
