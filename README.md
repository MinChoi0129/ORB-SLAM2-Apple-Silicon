# ORB-SLAM2 with Map Save/Load & macOS Apple Silicon Support

[![License: GPLv3](https://img.shields.io/badge/License-GPLv3-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20macOS-lightgrey)](https://github.com)
[![Build](https://img.shields.io/badge/Build-Passing-brightgreen)](https://github.com)

맵 저장/로드 기능과 macOS Apple Silicon (M1/M2/M3) 완벽 지원이 추가된 ORB-SLAM2 구현

**주요 개선사항:**
- 💾 맵 저장/로드 기능으로 영속적인 SLAM 구현
- 🍎 macOS Apple Silicon (ARM64) 네이티브 지원 및 3D Viewer 동작
- 🔧 OpenCV 4 호환 및 C++17 표준 준수
- 📍 저장된 맵 기반 실시간 재위치결정
- 🚀 멀티플랫폼: Linux (Ubuntu/Debian) 및 macOS

---

### 개요

ORB-SLAM2는 모노큘러, 스테레오, RGB-D 카메라를 지원하는 실시간 SLAM 시스템입니다. 이 프로젝트는 원본에 **맵 저장/로드**와 **macOS Apple Silicon 네이티브 지원**을 추가한 향상된 버전입니다.

**핵심 기능:**
- 💾 **맵 영속성**: Boost Serialization 기반 맵 저장/로드
- 🍎 **Apple Silicon 네이티브**: M1/M2/M3 칩에서 3D Viewer까지 완벽 동작
- 🚀 **실시간 SLAM**: 모노큘러/스테레오/RGB-D 카메라 지원
- 📍 **재위치결정**: 저장된 맵 기반 카메라 위치 추정
- 🔧 **현대적 스택**: OpenCV 4, C++17, CMake 3.10+

### 의존성 설치

#### Linux (Ubuntu 20.04+)

```bash
# 시스템 패키지 설치
sudo apt-get update
sudo apt-get install -y \
    build-essential cmake git \
    libopencv-dev libeigen3-dev \
    libboost-all-dev libglew-dev

# Pangolin 빌드
cd ~/Downloads
git clone https://github.com/stevenlovegrove/Pangolin.git
cd Pangolin
mkdir build && cd build
cmake .. -DBUILD_PANGOLIN_PYTHON=OFF
make -j$(nproc)
sudo make install
```

#### macOS Apple Silicon (M1/M2/M3)

**중요**: macOS에서는 모든 주요 의존성을 소스에서 ARM64 네이티브로 빌드해야 합니다.

##### 1. OpenCV 4 + Contrib 소스 빌드

```bash
# OpenCV 및 OpenCV Contrib 다운로드
cd ~/Downloads
git clone https://github.com/opencv/opencv.git
git clone https://github.com/opencv/opencv_contrib.git

# 빌드
cd opencv
mkdir build && cd build
cmake .. \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_INSTALL_PREFIX=/usr/local \
    -DOPENCV_EXTRA_MODULES_PATH=../../opencv_contrib/modules \
    -DBUILD_EXAMPLES=OFF \
    -DBUILD_TESTS=OFF \
    -DBUILD_PERF_TESTS=OFF
make -j$(sysctl -n hw.ncpu)
sudo make install
```

##### 2. Eigen3 소스 빌드

```bash
cd ~/Downloads
git clone https://gitlab.com/libeigen/eigen.git
cd eigen
mkdir build && cd build
cmake .. -DCMAKE_INSTALL_PREFIX=/usr/local
sudo make install
```

##### 3. Boost 소스 빌드 및 설치

```bash
cd ~/Downloads
wget https://boostorg.jfrog.io/artifactory/main/release/1.84.0/source/boost_1_84_0.tar.gz
tar -xzf boost_1_84_0.tar.gz
cd boost_1_84_0

# Bootstrap 및 빌드
./bootstrap.sh --prefix=/usr/local
./b2 install --with-filesystem --with-system --with-serialization
```

##### 4. Pangolin 소스 빌드 (Python 바인딩 제외)

```bash
cd ~/Downloads
git clone https://github.com/stevenlovegrove/Pangolin.git
cd Pangolin
rm -rf build && mkdir build && cd build
cmake .. \
    -DBUILD_PANGOLIN_PYTHON=OFF \
    -DCMAKE_INSTALL_PREFIX=/usr/local
make -j$(sysctl -n hw.ncpu)
sudo make install
```

##### 5. GLEW (선택사항)

GLEW는 시스템에 이미 설치되어 있을 수 있습니다. 없다면:

```bash
brew install glew
# 또는 소스 빌드
cd ~/Downloads
git clone https://github.com/nigels-com/glew.git
cd glew
make
sudo make install
```

**의존성 요약:**
- **OpenCV 4** (contrib 포함): 이미지 처리 및 특징점 추출
- **Eigen3**: 선형대수 연산 라이브러리
- **Boost**: filesystem, system, serialization 컴포넌트
- **Pangolin**: 3D 시각화 (Python 바인딩 제외)
- **GLEW**: OpenGL Extension Wrangler (macOS 필수)

### ORB-SLAM2 빌드

모든 의존성 설치 후 ORB-SLAM2를 빌드합니다:

```bash
# 저장소 클론
git clone https://github.com/your-username/ORB-SLAM2-macOS.git
cd ORB-SLAM2-macOS

# 빌드 디렉토리 생성 및 빌드
mkdir build && cd build
cmake ..
make -j$(nproc)  # Linux
make -j$(sysctl -n hw.ncpu)  # macOS
```

빌드가 완료되면 `build/` 디렉토리에 다음 실행 파일이 생성됩니다:
- `slam_webcam`: 웹캠 기반 실시간 SLAM
- `slam_video`: 비디오 파일 SLAM
- `relocalization_webcam`: 웹캠 재위치결정
- `relocalization_video`: 비디오 재위치결정
- `binary_vocabulary_creator`: 어휘 변환 도구

#### macOS 빌드 참고사항

1. **메인 스레드 Viewer 지원**
   - macOS NSApplication은 메인 스레드에서 UI를 요구합니다
   - Viewer는 메인 스레드에서, SLAM 처리는 백그라운드에서 실행
   - `std::async` 패턴으로 안정적인 멀티스레딩 구현

2. **ARM64 네이티브 실행**
   - 모든 의존성이 Apple Silicon 네이티브로 컴파일됨
   - Rosetta 2 없이 최대 성능 발휘

3. **빌드 문제 해결**
   - Pangolin이 `/usr/local`에 설치되었는지 확인
   - Python 바인딩이 비활성화되었는지 확인
   - `pkg-config --modversion opencv4`로 OpenCV 버전 확인

### 실행 방법

#### 사전 준비

모든 예제는 `build` 디렉토리에서 실행해야 합니다:
- `data/vocabulary/ORBvoc.bin` 파일 필요 (ORB 어휘)
- `data/map/` 디렉토리 자동 생성됨
- 웹캠 예제는 카메라 접근 권한 필요

#### 1. 실시간 웹캠 SLAM

```bash
cd build
./slam_webcam
```

프로그램 실행 시:
1. 맵 파일 이름 입력 (예: `my_map`)
2. 웹캠이 자동으로 켜짐
3. 3D Viewer 창에서 실시간 SLAM 확인
4. `q` 키를 눌러 종료 및 맵 저장

맵은 `data/map/my_map.bin`에 저장됩니다.

#### 2. 비디오 파일 SLAM

```bash
cd build
./slam_video
```

- 비디오 파일은 `../data/video/` 폴더에 위치
- 프롬프트에서 파일명 입력
- 비디오 재생하며 SLAM 수행

#### 3. 웹캠 재위치결정

```bash
cd build
./relocalization_webcam
```

- 이전에 저장한 맵 파일 로드
- 웹캠으로 실시간 카메라 위치 추정
- 저장된 맵 기준으로 즉시 위치 인식

#### 4. 비디오 재위치결정

```bash
cd build
./relocalization_video
```

- 저장된 맵과 비디오를 사용해 카메라 궤적 복원

### 출력 파일

- **`KeyFrameTrajectory.txt`**: TUM RGB-D 형식 카메라 궤적
  ```
  timestamp tx ty tz qx qy qz qw
  ```
- **`data/map/[맵이름].bin`**: 직렬화된 맵 파일 (Boost Serialization)

### 기술적 개선사항

이 프로젝트는 원본 ORB-SLAM2에 다음 개선사항을 추가했습니다:

#### 1. 맵 영속성 (Map Persistence)

- **Boost Serialization 기반 저장/로드**
  - `KeyFrame`, `MapPoint`, `KeyFrameDatabase` 직렬화
  - 바이너리 형식으로 효율적인 저장
  - 재시작 시 기존 맵 재사용 가능

#### 2. macOS Apple Silicon 완벽 호환

- **C++17 표준 준수**
  - `std::tr1` 네임스페이스 → `std` 표준 라이브러리
  - GCC 전용 `stdint-gcc.h` → 표준 `<cstdint>`
  - 5개 g2o 파일, 1개 DBoW2 파일 수정

- **Eigen Allocator 타입 수정**
  - `std::pair<const KeyFrame*, g2o::Sim3>` → `std::pair<KeyFrame*const, g2o::Sim3>`
  - Boost Serialization 호환성 확보

- **메인 스레드 Viewer 실행**
  - macOS NSApplication 요구사항 충족
  - `std::async` 패턴으로 SLAM과 UI 분리
  - `System::RunViewer()` 메소드 추가

#### 3. 현대적 빌드 시스템

- **OpenCV 4 지원**: 최신 OpenCV API 사용
- **CMake 크로스 플랫폼**: Linux/macOS 통합 빌드
- **의존성 자동 감지**: Pangolin, GLEW, Boost 자동 탐지

### 수정된 파일 목록

**Third-party 라이브러리:**
- `Thirdparty/g2o/g2o/core/hyper_graph.h`
- `Thirdparty/g2o/g2o/core/estimate_propagator.h`
- `Thirdparty/g2o/g2o/core/marginal_covariance_cholesky.h`
- `Thirdparty/g2o/g2o/core/robust_kernel.h`
- `Thirdparty/g2o/g2o/core/sparse_block_matrix_ccs.h`
- `Thirdparty/DBoW2/DBoW2/FORB.cpp`

**ORB-SLAM2 코어:**
- `include/System.h` - RunViewer() 메소드 추가
- `src/System.cc` - 메인 스레드 Viewer 지원
- `include/LoopClosing.h` - Eigen allocator 수정
- `src/examples/slam_webcam.cpp` - async 패턴 적용

### 크레딧 및 라이선스

이 프로젝트는 Raul Mur-Artal, Juan D. Tardos, J. M. M. Montiel, Dorian Galvez-Lopez의 [ORB-SLAM2](https://github.com/raulmur/ORB_SLAM2)를 기반으로 합니다.

**이 Fork의 추가 기능:**
- 맵 저장/로드 기능 구현
- macOS Apple Silicon (ARM64) 네이티브 지원
- OpenCV 4 호환성
- C++17 표준 준수

### 라이선스

ORB-SLAM2는 [GPLv3 라이선스](https://github.com/raulmur/ORB_SLAM2/blob/master/License-gpl.txt)로 배포됩니다.

### 논문 인용

학술 연구에서 ORB-SLAM2를 사용하는 경우 원 논문을 인용해 주세요:

```bibtex
@article{murTRO2015,
  title={{ORB-SLAM}: a Versatile and Accurate Monocular {SLAM} System},
  author={Mur-Artal, Ra\'ul, Montiel, J. M. M. and Tard\'os, Juan D.},
  journal={IEEE Transactions on Robotics},
  volume={31},
  number={5},
  pages={1147--1163},
  doi = {10.1109/TRO.2015.2463671},
  year={2015}
}
```

### 문제 해결

**빌드 오류:**
- Pangolin이 `/usr/local`에 올바르게 설치되었는지 확인
- `pkg-config --modversion opencv4`로 OpenCV 버전 확인
- Boost 버전이 1.65 이상인지 확인

**런타임 오류:**
- `data/vocabulary/ORBvoc.bin` 파일 존재 확인
- macOS에서 카메라 권한 설정 확인
- 웹캠 인덱스 확인 (기본값: 1, 필요시 0으로 변경)

**기여하기:**
- Pull Request 환영
- Issue 리포팅 시 시스템 정보와 빌드 로그 첨부
- [CONTRIBUTING.md](CONTRIBUTING.md) 참고
