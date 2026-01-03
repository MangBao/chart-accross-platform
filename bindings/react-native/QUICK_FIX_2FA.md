# ⚡ Quick Fix: Enable 2FA để Publish

Bạn đang gặp lỗi **403 Forbidden** vì npm yêu cầu **2FA (Two-Factor Authentication)** để publish packages.

---

## 🎯 Solution: Enable 2FA (5 phút)

### Step 1: Enable 2FA trên npm.com

1. **Mở browser và vào:**
   ```
   https://www.npmjs.com/settings/[your-username]/security
   ```
   (Thay `[your-username]` bằng username npm của bạn)

2. **Enable 2FA:**
   - Tìm section "Two-Factor Authentication"
   - Click **"Enable Two-Factor Authentication"**
   - Chọn **"Authenticator App"** (khuyến nghị)
   - Scan QR code với:
     - Google Authenticator
     - Microsoft Authenticator
     - Authy
     - Hoặc bất kỳ authenticator app nào
   - Enter verification code để confirm
   - **Lưu backup codes** (quan trọng!)

### Step 2: Logout và Login lại

```bash
# Logout
npm logout

# Login lại (sẽ yêu cầu 2FA code)
npm login

# Enter:
# - Username: your-username
# - Password: your-password
# - Email: your-email@example.com
# - One-time password: (enter 2FA code từ authenticator app)
```

### Step 3: Publish

```bash
cd bindings/react-native
npm publish --access public
```

---

## 🔑 Alternative: Granular Access Token (Nếu không muốn 2FA)

### Step 1: Tạo Token

1. **Vào:**
   ```
   https://www.npmjs.com/settings/[your-username]/tokens
   ```

2. **Generate New Token:**
   - Click **"Generate New Token"**
   - Type: **Granular Access Token**
   - Name: `chart-library-native-publish`
   - Expiration: 90 days (hoặc tùy chọn)
   - Permissions:
     - ✅ **Read packages**
     - ✅ **Publish packages**
   - Click **"Generate Token"**

3. **Copy Token** (chỉ thấy 1 lần - lưu lại!)

### Step 2: Login với Token

```bash
npm logout
npm login --auth-type=legacy

# Enter:
# Username: your-username
# Password: (paste TOKEN here, NOT password!)
# Email: your-email@example.com
```

### Step 3: Publish

```bash
npm publish --access public
```

---

## ✅ Verify 2FA is Enabled

Sau khi enable 2FA, bạn có thể verify:

1. **Check trên npm.com:**
   - Vào: https://www.npmjs.com/settings/[your-username]/security
   - Sẽ thấy "Two-Factor Authentication: Enabled"

2. **Check trong terminal:**
   ```bash
   npm whoami
   # Should show your username
   ```

---

## 🚨 Important Notes

- **2FA là bắt buộc** để publish packages trên npm (từ 2022)
- **Granular tokens** chỉ valid 90 days và cũng require 2FA by default
- **Backup codes** - Lưu lại để phòng khi mất phone!

---

## 📞 Need Help?

- npm 2FA Docs: https://docs.npmjs.com/configuring-two-factor-authentication
- Token Guide: https://docs.npmjs.com/creating-and-viewing-access-tokens

---

**Sau khi enable 2FA, chạy lại:**
```bash
npm logout
npm login
npm publish --access public
```

🎉 Package của bạn đã sẵn sàng (19.2 kB, 26 files) - chỉ cần 2FA để publish!

