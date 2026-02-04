# 📦 Publishing Guide

Hướng dẫn publish `chart-library-native` lên npm.

---

## 📋 Pre-Publishing Checklist

Trước khi publish, đảm bảo:

- [ ] Version đã được update trong `package.json`
- [ ] `CHANGELOG.md` đã được update
- [ ] Build thành công: `npm run build` (nếu có TypeScript)
- [ ] Tests pass (nếu có)
- [ ] `README.md` đã complete
- [ ] `LICENSE` file có mặt
- [ ] `.npmignore` đã đúng
- [ ] Git repo clean: `git status`
- [ ] npm account đã login: `npm whoami`

---

## 🚀 Publishing Steps

### Step 1: Login to npm

```bash
npm login

# Enter your credentials:
# Username: your-username
# Password: your-password
# Email: your-email@example.com
```

### Step 2: Build (if needed)

```bash
# If you have TypeScript, build first
npm run build

# Verify lib/ folder is created (if using TypeScript)
ls -la lib/
```

### Step 3: Test Package Locally

```bash
# Create a tarball
npm pack

# This creates: chart-library-native-1.0.0.tgz

# Test in a test project
cd /path/to/test-project
npm install ../chart-library-native/chart-library-native-1.0.0.tgz

# Test imports work
# Then uninstall
npm uninstall chart-library-native
```

### Step 4: Publish to npm

```bash
# Make sure you're in bindings/react-native directory
cd bindings/react-native

# Publish
npm publish --access public

# For scoped packages (@scope/package), always use --access public
```

### Step 5: Verify Publication

```bash
# Check package is published
npm view chart-library-native

# Expected output:
# chart-library-native@1.0.0 | MIT | dist.tarball: https://...

# Test installation
npm install chart-library-native
```

---

## 📝 Version Management

### Bump Version

```bash
# Patch (1.0.0 → 1.0.1)
npm version patch

# Minor (1.0.0 → 1.1.0)
npm version minor

# Major (1.0.0 → 2.0.0)
npm version major
```

### After Version Bump

```bash
# Build
npm run build

# Commit and tag
git add .
git commit -m "chore: bump version to 1.0.1"
git tag v1.0.1
git push origin main
git push origin v1.0.1

# Publish
npm publish --access public
```

---

## 🔧 Troubleshooting

### Issue: `npm ERR! 403 Forbidden - Two-factor authentication or granular access token required`

**Solution:**

npm yêu cầu **Two-Factor Authentication (2FA)** hoặc **Granular Access Token** để publish packages.

#### Option 1: Enable 2FA (Recommended)

1. **Go to npm.com:**
   - Visit: https://www.npmjs.com/settings/[your-username]/security
   - Or: npm.com → Your Profile → Security Settings

2. **Enable 2FA:**
   - Click "Enable Two-Factor Authentication"
   - Follow the setup wizard
   - Use authenticator app (Google Authenticator, Authy, etc.)

3. **Login again with 2FA:**
   ```bash
   npm logout
   npm login
   # Enter username, password, and 2FA code when prompted
   ```

4. **Try publishing again:**
   ```bash
   npm publish --access public
   ```

#### Option 2: Use Granular Access Token (Alternative)

1. **Create Access Token:**
   - Go to: https://www.npmjs.com/settings/[your-username]/tokens
   - Click "Generate New Token"
   - Select "Granular Access Token"
   - Set permissions: **Read and Publish**
   - Enable "Bypass 2FA" (if available)
   - Copy the token (you'll only see it once!)

2. **Use Token:**
   ```bash
   # Method 1: Login with token
   npm login --auth-type=legacy
   # Username: your-username
   # Password: (paste your token here)
   # Email: your-email@example.com
   
   # Method 2: Set in .npmrc
   echo "//registry.npmjs.org/:_authToken=YOUR_TOKEN_HERE" > .npmrc
   ```

3. **Try publishing:**
   ```bash
   npm publish --access public
   ```

#### Option 3: Check Current Login Status

```bash
# Check if logged in
npm whoami

# If not logged in or wrong account
npm logout
npm login
```

### Issue: `npm ERR! 403 Forbidden` (Other causes)

**Solution:**
- Check if you're logged in: `npm whoami`
- For scoped packages, use `--access public`
- Verify package name is available
- Check if package name is already taken

### Issue: Version already published

**Solution:**
```bash
# Bump version
npm version patch  # or minor, major

# Then publish
npm publish --access public
```

### Issue: TypeScript types not found

**Solution:**
- Check `tsconfig.json` has `"declaration": true`
- Run `npm run build` to generate `.d.ts` files
- Verify `"types"` field in `package.json` points to correct file

### Issue: Published but can't install

**Solution:**
- Wait 5-10 minutes for npm mirrors to sync
- Clear cache: `npm cache clean --force`
- Try again: `npm install chart-library-native`

---

## 📊 Package Structure

Files included in npm package (from `package.json` "files" field):

```
chart-library-native/
├── index.js              ✅ Main entry point
├── index.d.ts            ✅ TypeScript types
├── src/                  ✅ Source files (for direct imports)
├── CMakeLists.txt        ✅ Build config
├── README.md             ✅ Documentation
├── LICENSE               ✅ License
└── EXPO_SETUP.md         ✅ Expo guide
```

Files excluded (via `.npmignore`):
- `node_modules/`
- `examples/`
- `docs/`
- `tests/`
- `.git/`
- Config files (tsconfig.json, etc.)

---

## 🎯 Post-Publishing

Sau khi publish thành công:

1. ✅ Verify trên npmjs.com: https://www.npmjs.com/package/chart-library-native
2. ✅ Test installation trong project mới
3. ✅ Create GitHub release với changelog
4. ✅ Update documentation links
5. ✅ Announce (nếu muốn)

---

## 📚 Next Steps

Sau khi publish:

- Monitor downloads: `npm view chart-library-native`
- Respond to issues on GitHub
- Plan next version features
- Consider adding CI/CD for auto-publishing

---

## 🔗 Useful Commands

```bash
# Check current version
npm view chart-library-native version

# Check all versions
npm view chart-library-native versions

# Check package info
npm view chart-library-native

# Unpublish (only within 72 hours)
npm unpublish chart-library-native@1.0.0

# Deprecate a version
npm deprecate chart-library-native@1.0.0 "Use version 1.1.0 instead"
```

---

Happy Publishing! 🎉

