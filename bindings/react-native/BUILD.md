# 🔧 Build Guide

## TypeScript Compilation (Optional)

TypeScript compilation is **optional** for this package because:
- Source files in `src/` can be used directly by TypeScript projects
- The package exports both compiled (`index.js`) and source (`src/`) files
- Users can import directly from `src/` for better tree-shaking

### Install TypeScript (for development)

```bash
npm install --save-dev typescript @types/react @types/react-native
```

### Build (if TypeScript is installed)

```bash
npm run build
```

This will compile TypeScript files from `src/` to `lib/` directory.

### Skip Build (if TypeScript is not installed)

The build script will gracefully skip if TypeScript is not installed:

```bash
npm run build
# Output: "TypeScript not installed, skipping build. Source files are in src/ and can be used directly."
```

## Publishing Without TypeScript

You can publish without TypeScript installed:

```bash
# TypeScript is optional
npm publish --access public
```

The package will include:
- `index.js` - Low-level JSI API (already compiled)
- `src/` - High-level API source files (TypeScript, can be used directly)
- `index.d.ts` - TypeScript definitions

Users can import:
- `import ChartLibrary from 'chart-library-native'` - Low-level API
- `import { useQuickMA } from 'chart-library-native/src'` - High-level API (TypeScript)

## For End Users

End users don't need to build anything. They can use the package directly:

```typescript
// Works without TypeScript compilation
import { useQuickMA } from 'chart-library-native/src';
```

If they have TypeScript in their project, it will compile the source files automatically.

