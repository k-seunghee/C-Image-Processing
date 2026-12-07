# C 영상처리 실습

대학 전공 수업(2021년 12월 3일, 12월 9일 과제)에서 **C언어로 256×256 흑백 raw 영상을 직접 읽고 처리**한 실습 모음입니다.
Visual Studio에서 작성했고, 결과는 영상 뷰어(ImagePro)로 확인했습니다.

> 수업 실습 과제이며 기초 수준의 구현입니다.

## 구성

| 폴더 | 파일 | 내용 |
|---|---|---|
| `01_brightness_blend_histogram` | `brightness.c` | 밝기 상수를 입력받아 밝게 하기 (255 초과 오버플로 방지) |
| | `blend.c` | 두 영상(lena, flower)을 입력한 비율로 합성 |
| | `histogram_text.c` | 밝기값별 화소 수를 텍스트로 출력 |
| | `histogram_image.c` | 히스토그램을 막대 그래프 영상으로 저장 |
| `02_flip_and_mask` | `flip.c` | 상하·좌우·상하+좌우 반전 |
| | `circle_mask.c`, `circle_mask_inverted.c` | 중앙 원형 마스크 / 밝기 반전을 더한 마스크 |
| | `image_io.c/.h` | 영상 읽기·저장 함수를 분리한 모듈 |
| `03_modular_random_circles` | `random_circles.c` | 위치·크기·밝기가 무작위인 원 30개 그리기 |
| | `save_image.c`, `image_io.h` | 저장 함수 분리 |

각 폴더의 `screenshots/`에 실행 결과 화면이 있습니다.

## 배운 내용

- 파일 입출력(`fopen`, `fread`, `fwrite`)과 2차원 배열로 영상 데이터 다루기
- 화소 값 범위(0~255) 처리와 오버플로 방지 (`int`로 계산 후 범위 제한)
- 히스토그램 계산, 좌표 반전, 원의 방정식을 이용한 마스크
- 함수와 헤더(`.h`)를 분리한 모듈화

## 실행 방법 (Windows, Visual Studio)

1. `c:/sample/` 폴더를 만들고 256×256 8bit raw 영상 `lena.raw`, `flower.raw`를 넣습니다. (영상 파일은 저장소에 포함하지 않았습니다.)
2. 폴더별로 `.c` 파일을 컴파일합니다. 모듈을 쓰는 예제는 함께 컴파일합니다.
   - `02_flip_and_mask`: `circle_mask.c`와 `image_io.c`
   - `03_modular_random_circles`: `random_circles.c`와 `save_image.c`
3. 결과 raw 파일은 raw 형식을 지원하는 영상 뷰어로 확인합니다.

## 정리하면서 수정한 부분

원본 수업 과제를 이 저장소에 올리면서 아래를 고쳤습니다.

- 반전 코드에서 배열 범위를 벗어나는 인덱스(`256 - i`)를 `255 - i`로 수정
- `blend.c`: `unsigned char`에 값을 직접 더해 255 초과 시 값이 되감기던 문제를, `int`로 계산해 가중 평균으로 바꿔 해결
- `histogram_image.c`: 빈도가 256을 넘을 때 배열 범위를 벗어나던 문제를 막대 길이 제한으로 해결
- `main()` 반환형 지정, 입력 파일 열기 실패 처리, 변수 이름 정리

`screenshots/`의 결과 화면은 수정 전 코드로 실행한 것입니다. `blend_result.png`에는 오버플로로 값이 되감겨 생긴 줄무늬가 보이며, 이를 확인하고 `blend.c`를 `int`로 계산하는 가중 평균 방식으로 고쳤습니다.
