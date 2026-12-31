import Foundation
import PackagePlugin

/// 고른 어댑터가 필요로 하는 서드파티 SDK 버전이 설치된 버전과 다르면 빌드를 중단한다.
@main
struct GFPSDKMediationSDKCheck: BuildToolPlugin {
    func createBuildCommands(context: PluginContext, target: Target) async throws -> [Command] {
        guard let target = target as? SwiftSourceModuleTarget else { return [] }

        // 매니페스트가 넘긴 "<trait>_requires_<제품>_<버전>" 형식의 조건
        for condition in target.compilationConditions {
            guard let separator = condition.range(of: "_requires_") else { continue }
            let trait = condition[..<separator.lowerBound]
            let requirement = condition[separator.upperBound...]

            for package in context.package.dependencies.map(\.package) {
                guard let product = package.products.first(where: { requirement.hasPrefix("\($0.name)_") }),
                      let installed = package.installedVersion else { continue }
                let required = requirement.dropFirst(product.name.count + 1).replacingOccurrences(of: "_", with: ".")
                if installed != required {
                    Diagnostics.error("[GFPSDK] \(trait) 어댑터는 \(product.name) \(required) 버전이 필요합니다. (현재 \(installed)) 앱에 \(package.sourceURL) 패키지를 Exact Version \(required)로 추가하세요.")
                }
            }
        }
        return []
    }
}

private extension Package {
    var installedVersion: String? {
        switch origin {
        case .repository(_, let version, _), .registry(_, let version): version
        default: nil
        }
    }

    var sourceURL: String {
        if case .repository(let url, _, _) = origin { url } else { displayName }
    }
}
