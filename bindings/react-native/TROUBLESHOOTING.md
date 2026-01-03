# 🔧 Troubleshooting - chart-library-native

Common issues and solutions when using chart-library-native.

---

## Installation Issues

### ❌ "ChartLibrary: JSI module not found"

**Problem**: The native module is not properly linked.

**Solutions**:

1. **React Native CLI**: Rebuild the app

```bash
# iOS
cd ios && pod install && cd ..
npx react-native run-ios

# Android
npx react-native run-android
```

2. **Expo**: Make sure you're using Development Build (NOT Expo Go)

```bash
# Build custom dev client
eas build --profile development --platform ios
# or
eas build --profile development --platform android
```

3. **Clean cache**:

```bash
# Clear Metro bundler cache
npx react-native start --reset-cache

# iOS clean
cd ios && rm -rf Pods Podfile.lock && pod install && cd ..

# Android clean
cd android && ./gradlew clean && cd ..
```

---

### ❌ "Cannot find module 'chart-library-native/src'"

**Problem**: Import path is incorrect.

**Solution**: Use correct import paths:

```typescript
// ✅ Correct
import { useQuickMA } from "chart-library-native/src";

// ❌ Wrong
import { useQuickMA } from "chart-library-native";
```

---

### ❌ Expo Go Error: "Module not found"

**Problem**: This library requires native code and cannot work with Expo Go.

**Solution**: Use Expo Development Build instead.

See [EXPO_SETUP.md](./EXPO_SETUP.md) for complete guide.

---

## Runtime Issues

### ❌ Getting NaN values in results

**Problem**: Insufficient data for calculation.

**Explanation**: Each indicator needs a minimum number of candles:

- MA20 needs at least 20 candles
- RSI14 needs at least 15 candles (period + 1)
- MACD needs at least ~35 candles

**Solution**:

```typescript
const ma = useQuickMA(closes);

// Check if data is valid
const currentMA = ma.lastValues.current;
if (currentMA === null || isNaN(currentMA)) {
  return <Text>Need more data (minimum 20 candles for MA20)</Text>;
}

// Use the value
return <Text>MA20: {currentMA.toFixed(2)}</Text>;
```

---

### ❌ "Period cannot exceed data size"

**Problem**: Trying to calculate MA50 with only 30 candles.

**Solution**: Ensure you have enough data:

```typescript
// Check data length before calculation
if (closes.length < 50) {
  return <Text>Need at least 50 candles for MA50</Text>;
}

const ma50 = useMA(closes, { period: 50, type: "simple" });
```

---

### ❌ Performance issues / Slow calculations

**Problem**: Recalculating indicators on every render.

**Solutions**:

1. **Memoize data**:

```typescript
// ✅ Good - only recalculates when marketData changes
const closes = useMemo(() => marketData.map((d) => d.close), [marketData]);

// ❌ Bad - creates new array every render
const closes = marketData.map((d) => d.close);
```

2. **Limit data size**:

```typescript
// Keep only last 1000 candles
const recentCloses = useMemo(() => closes.slice(-1000), [closes]);

const ma = useQuickMA(recentCloses);
```

3. **Use batch calculations**:

```typescript
// ✅ Better - single calculation
const indicators = useMultipleIndicators(closes, {
  ma: { period: 20, type: "simple" },
  rsi: { period: 14 },
  macd: { fast: 12, slow: 26, signal: 9 },
});

// ❌ Slower - multiple calculations
const ma = useQuickMA(closes);
const rsi = useQuickRSI(closes);
const macd = useQuickMACD(closes);
```

---

### ❌ Hooks returning unexpected values

**Problem**: Hook dependencies not set correctly.

**Solution**: Make sure data is properly memoized:

```typescript
// ✅ Correct
const closes = useMemo(
  () => priceData.map((p) => p.close),
  [priceData] // Dependency
);

const ma = useQuickMA(closes);

// ❌ Wrong - may cause infinite loop
const ma = useQuickMA(priceData.map((p) => p.close));
```

---

## Type Errors

### ❌ TypeScript: "Property 'X' does not exist"

**Problem**: Missing type imports.

**Solution**: Import types:

```typescript
import { useQuickKDJ, type CandleData } from "chart-library-native/src";

const candleData: CandleData[] = [
  { high: 105, low: 98, close: 102 },
  // ...
];

const kdj = useQuickKDJ(candleData);
```

---

### ❌ "Argument of type 'X' is not assignable to parameter"

**Problem**: Incorrect data structure.

**Solutions**:

For KDJ and DMI, use proper candle data structure:

```typescript
// ✅ Correct for KDJ
const candleData: CandleData[] = [
  { high: 105, low: 98, close: 102 },
  { high: 106, low: 100, close: 104 },
];

const kdj = useQuickKDJ(candleData);

// ✅ Correct for DMI
const fullCandleData: CandleData[] = [
  { open: 100, high: 105, low: 98, close: 102 },
  { open: 102, high: 106, low: 100, close: 104 },
];

const dmi = useQuickDMI(fullCandleData);

// ❌ Wrong - DMI needs open price
const dmi = useQuickDMI([
  { high: 105, low: 98, close: 102 }, // Missing 'open'
]);
```

---

## Build Errors

### ❌ iOS Build Failed: "No such module 'ChartLibrary'"

**Solutions**:

1. Install pods:

```bash
cd ios
pod install
cd ..
```

2. Clean build:

```bash
cd ios
rm -rf Pods Podfile.lock
pod install
cd ..
```

3. Check Xcode version (requires Xcode 12+)

---

### ❌ Android Build Failed: "Task :app:linkDebugSharedLibrary FAILED"

**Solutions**:

1. Clean Gradle cache:

```bash
cd android
./gradlew clean
cd ..
```

2. Check NDK version in `android/build.gradle`:

```gradle
android {
    ndkVersion "21.4.7075529"  // Or newer
}
```

3. Invalidate cache in Android Studio:
   File → Invalidate Caches / Restart

---

## Data Issues

### ❌ "Invalid period" error

**Problem**: Period value is invalid (< 1 or > data length).

**Solution**:

```typescript
// ✅ Validate period
const period = Math.min(20, closes.length);
const ma = useMA(closes, { period, type: "simple" });

// Or handle error
try {
  const ma = useMA(closes, { period: 50, type: "simple" });
} catch (error) {
  console.error("MA calculation failed:", error);
}
```

---

### ❌ "Insufficient data for MACD calculation"

**Problem**: Not enough data for MACD (needs ~35+ candles).

**Solution**:

```typescript
const MIN_CANDLES_FOR_MACD = 35;

if (closes.length < MIN_CANDLES_FOR_MACD) {
  return <Text>Loading more data...</Text>;
}

const macd = useQuickMACD(closes);
```

---

## Expo-Specific Issues

### ❌ "Invariant Violation: TurboModuleRegistry.get"

**Problem**: Trying to use in Expo Go.

**Solution**: This library requires Expo Development Build. See [EXPO_SETUP.md](./EXPO_SETUP.md)

---

### ❌ Build fails with "no such module"

**Problem**: Plugin not configured.

**Solution**: Add plugin to `app.json`:

```json
{
  "expo": {
    "plugins": [["chart-library-native", {}]]
  }
}
```

Then rebuild:

```bash
eas build --profile development --platform ios
```

---

## Best Practices to Avoid Issues

### ✅ Always memoize data

```typescript
const closes = useMemo(() => data.map((d) => d.close), [data]);
```

### ✅ Check data length

```typescript
if (closes.length < 20) {
  return <Text>Need more data</Text>;
}
```

### ✅ Handle loading and errors

```typescript
if (ma.loading) return <ActivityIndicator />;
if (ma.error) return <Text>Error: {ma.error.message}</Text>;
```

### ✅ Limit data size for performance

```typescript
const recentData = closes.slice(-1000);
```

### ✅ Use TypeScript for type safety

```typescript
import type { CandleData, MACDResult } from "chart-library-native/src";
```

---

## Still Having Issues?

1. **Check package version**: Make sure you have the latest version

```bash
npm list chart-library-native
```

2. **Update package**:

```bash
npm update chart-library-native
```

3. **Check GitHub Issues**:
   https://github.com/yourusername/chart-across-platform/issues

4. **Create new issue** with:
   - Package version
   - React Native version
   - Platform (iOS/Android)
   - Error message
   - Minimal reproduction code

---

## See Also

- [Getting Started](./GETTING_STARTED.md)
- [API Reference](./API_REFERENCE.md)
- [Examples](./EXAMPLES.md)
- [Expo Setup Guide](./EXPO_SETUP.md)

---

Made with ❤️ for React Native traders
