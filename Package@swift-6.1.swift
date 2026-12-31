// swift-tools-version: 6.1
// The swift-tools-version declares the minimum version of Swift required to build this package.

import PackageDescription

// 어댑터 바이너리는 각 어댑터 태그의 Release zip을 쓴다
let releaseURL = "https://github.com/naver/nam-sdk-ios/releases/download"

struct Adapter {
    let name: String
    let versions: [(version: String, checksum: String)] // 최신 버전을 맨 앞에 둔다
    let product: String
    let package: String
    var hasResource = false

    var traits: [String] { versions.map { trait($0.version) } }
    var resource: String { "GFPSDKMediation\(name)_Resource" }

    // DSP 이름만 고르면(예: DFP) 최신 버전이 켜진다
    var traitDefinitions: [Trait] {
        [.trait(name: name, enabledTraits: [trait(versions[0].version)])] + traits.map { .trait(name: $0) }
    }

    func trait(_ version: String) -> String {
        "\(name)_" + version.split(separator: ".").joined(separator: "_")
    }
    func binary(_ version: String) -> String { "\(trait(version))_Binary" }

    // 최신 어댑터와 서드파티 SDK 버전이 다른 이전 어댑터. SPM은 최신 SDK를 받으므로 버전을 검사한다
    var outdated: [String] { versions.map(\.version).filter { sdk($0) != sdk(versions[0].version) } }
    var sdkChecks: [SwiftSetting] {
        outdated.map {
            .define("\(trait($0))_requires_\(product)_" + sdk($0).joined(separator: "_"), .when(traits: [trait($0)]))
        }
    }

    // 어댑터 버전은 <서드파티 SDK 버전>.<리비전> 형식이다
    func sdk(_ version: String) -> [Substring] { version.split(separator: ".").dropLast() }

    // trait를 고른 어댑터와 그 서드파티 SDK만 앱에 들어간다
    var dependencies: [Target.Dependency] {
        [.product(name: product, package: package, condition: .when(traits: Set(traits)))]
            + versions.map { .target(name: binary($0.version), condition: .when(traits: [trait($0.version)])) }
            + (hasResource ? [.target(name: resource, condition: .when(traits: Set(traits)))] : [])
    }

    var targets: [Target] {
        var result: [Target] = versions.map {
            .binaryTarget(
                name: binary($0.version),
                url: "\(releaseURL)/\(name)-\($0.version)/GFPSDKMediation\(name).xcframework.zip",
                checksum: $0.checksum
            )
        }
        if hasResource {
            result.append(.target(
                name: resource,
                path: "AdMediationSDK/SPM/Sources/Mediation\(name)_Resource",
                resources: [.process("../../../\(name)/ResourceBundle/GFP\(name)Resource.bundle")]
            ))
        }
        return result
    }
}

let adapters = [
    Adapter(name: "AppLovin",
            versions: [
                ("13.5.1.4", "12cb7e6f5a54aef3d548c162ffba66455ef6bd66966e122424e0f31c1fdecca5"),
                ("13.5.1.3", "701613a00dcd7fffd5b44425714d31c924da1ff41bb31c81bd030ea408f9ea02"),
            ],
            product: "AppLovinSDK", package: "AppLovin-MAX-Swift-Package"),
    Adapter(name: "ChartBoost",
            versions: [
                ("9.13.0.1", "a8eb204ae92517c77b6398f3c1a16183d82adfdd1188c95af94fcc6ab44d5b30"),
                ("9.13.0.0", "e92376eaccaf3d7306690cf1971f4766e29e729d192875e33d6eb8a64dd6c27e"),
            ],
            product: "ChartboostSDK", package: "chartboost-monetization-ios-sdk"),
    Adapter(name: "DFP",
            versions: [
                ("12.14.0.5", "30c46ba7fc8fad58a1f849cf45d56c09573f7835358b1f21b155ef4140d99092"),
                ("12.14.0.4", "a787ce4d108afae65c3bb0a62e7a02b088900b9b10cfdfdcd472f9c761be2d43"),
            ],
            product: "GoogleMobileAds", package: "swift-package-manager-google-mobile-ads"),
    Adapter(name: "DT",
            versions: [
                ("8.4.10.1", "e33364b9667386d9f18687b5f301d3badf098847663c72c4c7709a7edb85f54f"),
                ("8.4.2.4", "2da6783a9bd7e024a49c88aa1dbaf6067516e9a38acf8eba00f7f9ee210f368d"),
            ],
            product: "DTExchangeSDK", package: "DTExchangeSDK-iOS-SPM"),
    Adapter(name: "FAN",
            versions: [
                ("6.21.1.1", "b6cd7748075449cc7d023a802b523c7e7fe61adfa0f702b73ecfc2cce5a12d94"),
                ("6.21.1.0", "deec0e5952c3cc7fc2d42b867c57d2f6429fe09948c82222032d599a8cbb3d89"),
            ],
            product: "FBAudienceNetwork", package: "FBAudienceNetwork"),
    Adapter(name: "IMA",
            versions: [
                ("3.31.0.5", "5957c0d0178a6180fb4b3bcf643216ca139dd32fcf6b9ac7cd4f1eca072a957a"),
            ],
            product: "GoogleInteractiveMediaAds", package: "swift-package-manager-google-interactive-media-ads-ios", hasResource: true),
    Adapter(name: "LAN",
            versions: [
                ("3.0.1.1", "4b181af8591f6e68f573f53a6ddd80477bf0671ad6bc80a960e3b10d380e8f89"),
                ("3.0.1.0", "2d224a036bb6a387d015a0708c455917aed8cce78ee34b58d6de52704523bf9c"),
            ],
            product: "FiveAd", package: "swift-package-manager-fivead"),
    Adapter(name: "Moloco",
            versions: [
                ("4.10.0.2", "3a928dbcd8c88a217d0f3c544c65e03799cc6caca7accd8de2d8da4b5cf0afd0"),
                ("4.10.0.1", "976a42322392313bca848d0e9581645f4372a8fe2653fef22c2cabac47366b7b"),
            ],
            product: "MolocoSDK", package: "moloco-sdk-ios-spm"),
    Adapter(name: "Teads",
            versions: [
                ("6.2.1.2", "fdfdb20f893297e4242385b075526f1929fbe68126db92eafb70e202fcfd4976"),
                ("6.2.1.1", "1b18b909bb5f1b244ab87ea930ea7bacc3ac3946403729038a3fee820946561b"),
            ],
            product: "TeadsSDK", package: "TeadsSDK-iOS"),
    Adapter(name: "Vungle",
            versions: [
                ("7.7.4.0", "ccb6d0f8b7ee3049fc7f40a9f965b46752d92d907033e7d884b197caa6c7a721"),
                ("7.6.2.4", "8d28eca7bef1cff7acd3ef24af8a56bc4b6e6e46aafc93fed4f27436845fc716"),
            ],
            product: "VungleAdsSDK", package: "VungleAdsSDK-SwiftPackageManager"),
]

// 검사가 필요한 이전 어댑터를 고른 앱에서만 플러그인이 실행된다
let outdatedTraits = Set(adapters.flatMap { adapter in adapter.outdated.map(adapter.trait) })
let sdkCheckDependencies: [Target.Dependency] = outdatedTraits.isEmpty
    ? [] : [.target(name: "GFPSDKMediationSDKCheck_Target", condition: .when(traits: outdatedTraits))]

let package = Package(
    name: "GFPSDK",

    platforms: [
        .iOS(.v15),
    ],
    products: [
        .library(
            name: "GFPSDK",
            type: .static,
            targets: ["GFPSDKCore", "GFPSDKAdRenderer_Resource", "GFPSDKMediationNDA_Resource", "GFPSDKMediationNDAVideo_Resource", "GFPSDKMediation"]
        ),
    ],
    traits: Set(adapters.flatMap(\.traitDefinitions)),
    dependencies: [
        .package(url: "https://github.com/naver/nas-sdk-ios.git", .upToNextMinor(from: "1.6.2")),
        .package(url: "https://github.com/AppLovin/AppLovin-MAX-Swift-Package.git", exact: "13.5.1"),
        .package(url: "https://github.com/ChartBoost/chartboost-monetization-ios-sdk.git", exact: "9.13.0"),
        .package(url: "https://github.com/googleads/swift-package-manager-google-mobile-ads.git", exact: "12.14.0"),
        .package(url: "https://github.com/inner-active/DTExchangeSDK-iOS-SPM.git", "8.4.2"..."8.4.10"),
        .package(url: "https://github.com/facebook/FBAudienceNetwork.git", exact: "6.21.1"),
        .package(url: "https://github.com/googleads/swift-package-manager-google-interactive-media-ads-ios.git", exact: "3.31.0"),
        .package(url: "https://github.com/ly-ads-network/swift-package-manager-fivead.git", exact: "3.0.1"),
        .package(url: "https://github.com/moloco/moloco-sdk-ios-spm.git", exact: "4.10.0"),
        .package(url: "https://github.com/teads/TeadsSDK-iOS.git", exact: "6.2.1"),
        .package(url: "https://github.com/Vungle/VungleAdsSDK-SwiftPackageManager.git", "7.6.2"..."7.7.4"),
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
        
        // mediation
        .target(
            name: "GFPSDKMediation",
            dependencies: ["GFPSDKCore"] + adapters.flatMap(\.dependencies) + sdkCheckDependencies,
            path: "AdMediationSDK/SPM/Sources/Mediation"
        ),
        .target(
            name: "GFPSDKMediationSDKCheck_Target",
            path: "AdMediationSDK/SPM/Sources/MediationSDKCheck",
            swiftSettings: adapters.flatMap(\.sdkChecks),
            plugins: ["GFPSDKMediationSDKCheck"]
        ),
        .plugin(
            name: "GFPSDKMediationSDKCheck",
            capability: .buildTool(),
            path: "AdMediationSDK/SPM/Plugins/GFPSDKMediationSDKCheck"
        ),

        // Test
        .testTarget(
            name: "GFPSDKTests",
            dependencies: ["GFPSDKCore", "GFPSDKAdRenderer_Resource", "GFPSDKMediationNDA_Resource", "GFPSDKMediationNDAVideo_Resource"],
            path: "NAMSDK/SPM/Tests"
        )
    ] + adapters.flatMap(\.targets)
)
