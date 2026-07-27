# GitHub Actions 编译配置指南

## 📥 工具链下载

### Windows 版本（本地开发）

杰理官方提供 Windows 工具链下载：

- **Code::Blocks IDE**: https://pkgman.jieliapp.com/s/codeblocks
- **Windows 工具链**: https://pkgman.jieliapp.com/s/win-toolchain

安装后工具链位于：`C:\JL\pi32\bin`

### Linux 版本（CI/CD 使用）

杰理官方未公开提供 Linux 工具链，可通过以下途径获取：

1. **CSDN 下载**（需要积分）:
   - https://download.csdn.net/download/ahhyou/12182349
   - 文件名：`jl_toolchain_pi32_lto_1.5.3.rar`

2. **联系杰理技术支持**获取 Linux 版本

---

## 🔧 GitHub Actions 配置方案

### 方案 1：使用 Self-hosted Runner（推荐）

适合有 Windows 开发环境的情况。

#### 步骤：

1. **在仓库中添加 Self-hosted Runner**
   ```
   GitHub 仓库 → Settings → Actions → Runners → New self-hosted runner
   ```

2. **在 Windows 机器上安装 Runner**
   - 下载 runner 包
   - 解压并运行配置脚本
   - 安装 Windows 工具链到 `C:\JL\pi32`

3. **修改 workflow 使用 self-hosted runner**

   编辑 `.github/workflows/build.yml`：
   ```yaml
   jobs:
     build:
       runs-on: self-hosted  # 改为 self-hosted
       
       steps:
       - name: Checkout repository
         uses: actions/checkout@v4
       
       - name: Build project
         run: |
           cd sdk
           # Windows 工具链已在 PATH 中
           make clean
           make
   ```

### 方案 2：使用 Docker 容器

适合团队协作和云端编译。

#### 步骤：

1. **构建包含工具链的 Docker 镜像**

   创建 `Dockerfile`：
   ```dockerfile
   FROM ubuntu:22.04
   
   # 安装基础工具
   RUN apt-get update && apt-get install -y \
       build-essential \
       clang \
       make \
       git \
       wget \
       unzip
   
   # 添加杰理工具链（需要手动获取）
   # 将工具链复制到镜像中
   COPY jl_toolchain /opt/jieli
   
   ENV PATH="/opt/jieli/pi32v2/bin:${PATH}"
   WORKDIR /build
   ```

2. **构建并推送镜像到容器仓库**
   ```bash
   docker build -t your-registry/jieli-toolchain:latest .
   docker push your-registry/jieli-toolchain:latest
   ```

3. **修改 workflow 使用容器**
   ```yaml
   jobs:
     build:
       runs-on: ubuntu-latest
       container:
         image: your-registry/jieli-toolchain:latest
         credentials:
           username: ${{ secrets.DOCKER_USER }}
           password: ${{ secrets.DOCKER_PASS }}
   ```

### 方案 3：从 Secret URL 下载（已配置）

当前 workflow 支持从私有 URL 下载工具链。

#### 步骤：

1. **获取 Linux 工具链**
   - 从上述渠道下载 `jl_toolchain_pi32_lto` Linux 版本
   - 打包为 `.zip` 或 `.tar.gz`

2. **上传到私有存储**
   - GitHub Releases（私有仓库）
   - AWS S3 / 阿里云 OSS
   - 其他私有文件服务器

3. **配置 Repository Secret**
   ```
   仓库 → Settings → Secrets and variables → Actions → New repository secret
   
   Name: JIELI_TOOLCHAIN_URL
   Value: https://your-storage.com/jl_toolchain_linux.tar.gz
   ```

4. **Workflow 会自动下载并使用**

---

## ⚠️ 重要提示

1. **工具链许可**
   - 杰理工具链为专有软件
   - 确保遵守相关许可协议
   - 不要将工具链上传到公开仓库

2. **安全建议**
   - 使用私有存储存放工具链
   - 使用 repository secret 存储下载 URL
   - 定期更新工具链版本

3. **性能优化**
   - Self-hosted runner 编译速度最快
   - Docker 容器启动稍慢但环境一致
   - Secret URL 下载方式每次需要重新下载

---

## 📚 参考资料

- [杰理 SDK 入门教程](https://blog.csdn.net/qq_42014563/article/details/151393265)
- [GitHub Actions 官方文档](https://docs.github.com/en/actions)
- [Self-hosted runners](https://docs.github.com/en/actions/hosting-your-own-runners)

---

## ❓ 常见问题

### Q: 为什么不能直接下载？
A: 杰理工具链为专有软件，官方主要提供 Windows 版本。Linux 版本需要通过特定渠道获取。

### Q: 推荐哪种方案？
A: 
- **个人开发**：方案 1（Self-hosted runner）
- **团队协作**：方案 2（Docker 容器）
- **简单快速**：方案 3（Secret URL）

### Q: 工具链版本不匹配怎么办？
A: SDK 通常配套特定版本工具链，请使用官方推荐的版本。如有问题，联系杰理技术支持。