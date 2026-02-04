# 🔐 Publishing với 2FA (Two-Factor Authentication)

npm yêu cầu **2FA** hoặc **Granular Access Token** để publish packages từ năm 2022.

---

## ✅ Quick Fix: Enable 2FA

### Step 1: Enable 2FA trên npm.com

1. **Go to Security Settings:**
   ```
   https://www.npmjs.com/settings/[your-username]/security
   ```

2. **Enable 2FA:**
   - Click "Enable Two-Factor Authentication"
   - Choose "Authenticator App" (recommended)
   - Scan QR code với Google Authenticator, Authy, hoặc Microsoft Authenticator
   - Enter verification code để confirm

3. **Save backup codes** (quan trọng!)

### Step 2: Login lại với 2FA

```bash
# Logout current session
npm logout

# Login again
npm login

# Enter:
# - Username: your-username
# - Password: your-password
# - Email: your-email@example.com
# - One-time password: (enter 2FA code from authenticator app)
```

### Step 3: Publish

```bash
cd bindings/react-native
npm publish --access public
```

---

## 🔑 Alternative: Granular Access Token

Nếu không muốn enable 2FA, có thể dùng **Granular Access Token**:

### Step 1: Create Token

1. **Go to Tokens page:**
   ```
   https://www.npmjs.com/settings/[your-username]/tokens
   ```

2. **Generate New Token:**
   - Click "Generate New Token"
   - Type: **Granular Access Token**
   - Name: `chart-library-native-publish`
   - Expiration: Choose duration (30 days, 90 days, etc.)
   - Permissions:
     - ✅ **Read packages**
     - ✅ **Publish packages**
   - Click "Generate Token"

3. **Copy Token** (chỉ thấy 1 lần!)

### Step 2: Use Token

**Method 1: Login với token**

```bash
npm logout
npm login --auth-type=legacy

# Enter:
# Username: your-username
# Password: (paste token here, NOT your password!)
# Email: your-email@example.com
```

**Method 2: Set trong .npmrc**

```bash
# Create .npmrc in project root
echo "//registry.npmjs.org/:_authToken=YOUR_TOKEN_HERE" > .npmrc

# Or manually edit .npmrc:
# //registry.npmjs.org/:_authToken=npm_xxxxxxxxxxxxx
```

⚠️ **Important:** Add `.npmrc` to `.gitignore` để không commit token!

### Step 3: Publish

```bash
npm publish --access public
```

---

## 🔍 Verify Setup

```bash
# Check login status
npm whoami

# Should show your username

# Check token (if using .npmrc)
cat .npmrc
# Should show: //registry.npmjs.org/:_authToken=npm_...
```

---

## ❌ Common Errors

### Error: "Two-factor authentication required"

**Fix:** Enable 2FA hoặc dùng Granular Access Token (xem trên)

### Error: "Invalid token"

**Fix:**
- Token đã expire → Tạo token mới
- Token không có publish permission → Tạo token mới với publish permission
- Wrong token → Check lại .npmrc hoặc login lại

### Error: "403 Forbidden - Package name already taken"

**Fix:**
- Package name `chart-library-native` đã được sử dụng
- Đổi tên trong `package.json`:
  ```json
  {
    "name": "@your-username/chart-library-native"
  }
  ```
- Hoặc chọn tên khác

---

## 📝 Checklist

Trước khi publish:

- [ ] 2FA enabled HOẶC Granular Access Token created
- [ ] `npm whoami` shows correct username
- [ ] Package name available (check: `npm view chart-library-native`)
- [ ] Version number correct in `package.json`
- [ ] `npm run build` passes (if TypeScript)
- [ ] README.md complete
- [ ] LICENSE file present

---

## 🎯 Next Steps After Publishing

1. ✅ Verify on npm: https://www.npmjs.com/package/chart-library-native
2. ✅ Test installation: `npm install chart-library-native`
3. ✅ Create GitHub release
4. ✅ Update documentation

---

**Need Help?**
- npm 2FA Guide: https://docs.npmjs.com/configuring-two-factor-authentication
- Token Guide: https://docs.npmjs.com/creating-and-viewing-access-tokens

