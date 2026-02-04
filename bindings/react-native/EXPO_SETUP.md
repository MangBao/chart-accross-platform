# 📱 Expo Setup Guide cho Chart Library

## ⚠️ Quan Trọng: Expo Go KHÔNG hỗ trợ

**Expo Go** không thể sử dụng custom native modules như Chart Library vì:
- Expo Go chỉ chạy pre-built native code
- Không thể compile custom C++ code
- Không thể link native libraries

## ✅ Giải Pháp: Expo Development Build

Bạn cần sử dụng **Expo Development Build** (custom dev client) để sử dụng Chart Library.

---

## 🚀 Setup với Expo Development Build

### Bước 1: Tạo Expo Development Build

```bash
# Install Expo CLI
npm install -g expo-cli

# Tạo Expo project (nếu chưa có)
npx create-expo-app MyChartApp
cd MyChartApp

# Install chart-library-native
npm install chart-library-native
# hoặc
yarn add chart-library-native
```

### Bước 2: Configure Expo Config Plugin

Thêm plugin vào `app.json` hoặc `app.config.js`:

**app.json:**
```json
{
  "expo": {
    "name": "MyChartApp",
    "plugins": [
      "./node_modules/chart-library-native/app.plugin.js"
    ],
    "ios": {
      "bundleIdentifier": "com.yourapp.chart"
    },
    "android": {
      "package": "com.yourapp.chart"
    }
  }
}
```

**app.config.js:**
```javascript
export default {
  expo: {
    name: "MyChartApp",
    plugins: [
      "./node_modules/chart-library-native/app.plugin.js"
    ],
    ios: {
      bundleIdentifier: "com.yourapp.chart"
    },
    android: {
      package: "com.yourapp.chart"
    }
  }
};
```

### Bước 3: Manual Setup (Required)

Expo config plugin chỉ là helper. Bạn vẫn cần manual setup:

#### iOS Setup

1. **Prebuild để generate native code:**
```bash
npx expo prebuild
```

2. **Add native files vào Xcode project:**
- Mở `ios/YourApp.xcworkspace` trong Xcode
- Add files từ `node_modules/chart-library-native/src/`:
  - `ChartModule.cpp`
  - `ChartModule.h`
  - `helpers.cpp`
  - `helpers.h`

3. **Link chart_core library:**
   - Add `chart_core` static library to "Link Binary With Libraries"
   - Add header search paths:
     - `$(SRCROOT)/../node_modules/chart-library-native/src`
     - `$(SRCROOT)/../node_modules/chart-library-native/../../core`

4. **Register JSI Module trong AppDelegate:**

Tìm file `ios/YourApp/AppDelegate.mm` hoặc `AppDelegate.swift`:

**AppDelegate.mm (Objective-C++):**
```objc
#import <React/RCTBridge.h>
#import <jsi/jsi.h>
#import "ChartModule.h"

using namespace facebook;

- (BOOL)application:(UIApplication *)application didFinishLaunchingWithOptions:(NSDictionary *)launchOptions
{
  // ... existing code ...
  
  // Register ChartNative JSI module
  RCTBridge *bridge = [[RCTBridge alloc] initWithDelegate:self launchOptions:launchOptions];
  [bridge.batchedBridge executeSourceCode:bridge.batchedBridge.bundleURL onComplete:^(NSError *error) {
    if (!error) {
      jsi::Runtime *jsiRuntime = (jsi::Runtime *)bridge.batchedBridge.jsContext;
      if (jsiRuntime) {
        chart::reactnative::ChartModule::install(*jsiRuntime);
      }
    }
  }];
  
  return YES;
}
```

#### Android Setup

1. **Prebuild để generate native code:**
```bash
npx expo prebuild
```

2. **Add CMakeLists.txt:**

Copy `node_modules/chart-library-native/CMakeLists.txt` vào:
`android/app/src/main/cpp/CMakeLists.txt`

3. **Configure build.gradle:**

Trong `android/app/build.gradle`:

```gradle
android {
  // ... existing config ...
  
  externalNativeBuild {
    cmake {
      path "src/main/cpp/CMakeLists.txt"
    }
  }
  
  defaultConfig {
    // ... existing config ...
    externalNativeBuild {
      cmake {
        cppFlags "-std=c++17"
        arguments "-DCMAKE_BUILD_TYPE=Release"
      }
    }
  }
}

dependencies {
  // ... existing dependencies ...
  // Link chart_core library
  implementation project(':chart_core')
}
```

4. **Register JSI Module trong MainApplication:**

Tìm file `android/app/src/main/java/.../MainApplication.java`:

```java
import com.facebook.react.bridge.JSIModulePackage;
import com.facebook.react.bridge.JSIModuleSpec;
import com.facebook.react.bridge.JavaScriptContextHolder;
import com.facebook.react.bridge.ReactApplicationContext;

// Add native module registration
public class MainApplication extends Application implements ReactApplication {
  // ... existing code ...
  
  @Override
  protected JSIModulePackage getJSIModulePackage() {
    return new JSIModulePackage() {
      @Override
      public List<JSIModuleSpec> getJSIModules(
        ReactApplicationContext reactApplicationContext,
        JavaScriptContextHolder jsContextHolder
      ) {
        // Register ChartNative module
        ChartModule.install(jsContextHolder.get());
        return Collections.emptyList();
      }
    };
  }
}
```

### Bước 4: Build Development Build

```bash
# Build for iOS
npx expo run:ios

# Build for Android
npx expo run:android

# Hoặc build development build
eas build --profile development --platform ios
eas build --profile development --platform android
```

### Bước 5: Sử dụng trong App

```javascript
import ChartNative from 'chart-library-native';

// Sử dụng như bình thường
const closes = [100, 101, 102, 101, 100, 99, 98, 99, 100, 101];
const ma = ChartNative.calculateMA(closes, 5);
console.log('MA:', ma);
```

---

## 🔄 Workflow với Expo

### Development

1. **Sử dụng Development Build:**
   ```bash
   # Build và chạy development build
   npx expo run:ios
   # hoặc
   npx expo run:android
   ```

2. **Hot Reload vẫn hoạt động** cho JavaScript code
3. **Native code changes** cần rebuild

### Production Build

```bash
# Build production với EAS
eas build --platform ios
eas build --platform android
```

---

## ⚡ Alternative: Expo Bare Workflow

Nếu bạn muốn full control, có thể dùng **Expo Bare Workflow**:

```bash
# Tạo bare workflow project
npx create-expo-app --template bare-minimum MyChartApp

# Hoặc eject từ managed workflow
npx expo eject
```

Sau đó setup như React Native thông thường (xem README.md chính).

---

## 🆚 So Sánh: Expo Go vs Development Build

| Feature | Expo Go | Development Build |
|----------|---------|-------------------|
| Custom Native Modules | ❌ Không | ✅ Có |
| Chart Library | ❌ Không | ✅ Có |
| JSI Modules | ❌ Không | ✅ Có |
| Setup Complexity | ✅ Dễ | ⚠️ Phức tạp hơn |
| Development Speed | ✅ Nhanh | ⚠️ Cần build |
| Production Ready | ✅ Có | ✅ Có |

---

## 📝 Tóm Tắt

1. ✅ **Expo Development Build** - Có thể sử dụng Chart Library
2. ❌ **Expo Go** - KHÔNG thể sử dụng
3. ✅ **Expo Bare Workflow** - Có thể sử dụng (như React Native thông thường)
4. ⚠️ Cần manual setup native code (iOS/Android)
5. ✅ Hot reload vẫn hoạt động cho JS code

---

## 🆘 Troubleshooting

### Lỗi: "ChartNative is not available"

**Nguyên nhân:** JSI module chưa được register

**Giải pháp:**
1. Kiểm tra native code đã được add vào project chưa
2. Kiểm tra `ChartModule::install()` đã được gọi chưa
3. Rebuild native code: `npx expo run:ios` hoặc `npx expo run:android`

### Lỗi: "Module not found"

**Nguyên nhân:** Package chưa được install

**Giải pháp:**
```bash
npm install chart-library-native
# hoặc
yarn add chart-library-native
```

### Lỗi: Build failed

**Nguyên nhân:** Native dependencies chưa được link

**Giải pháp:**
1. Kiểm tra CMakeLists.txt đã được add chưa (Android)
2. Kiểm tra Xcode project đã link libraries chưa (iOS)
3. Clean build: `npx expo prebuild --clean`

---

## 📚 Tài Liệu Tham Khảo

- [Expo Development Build](https://docs.expo.dev/development/introduction/)
- [Expo Config Plugins](https://docs.expo.dev/config-plugins/introduction/)
- [Expo Prebuild](https://docs.expo.dev/workflow/prebuild/)
- [React Native JSI](https://reactnative.dev/docs/the-new-architecture/landing-page)

