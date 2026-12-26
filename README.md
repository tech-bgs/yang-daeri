# 양 대리

새해 목표를 맡기면 오늘 할 일을 얼굴에 띄워 주는 책상 위의 양, **양 대리**의 보드 프로그램이에요.

![양 대리 얼굴](face.png)

앱은 필요 없어요. 보드에 한 번 넣으면 전원만 꽂아도 양 혼자서 돌아가요.

## 준비물

| 무엇 | 설명 |
|---|---|
| 보드 | Waveshare ESP32-S3-Touch-AMOLED-1.64 · **[보드 구매](https://s.click.aliexpress.com/e/_c32RO9Ln)** |
| USB-C 선 | 데이터가 되는 선 (충전 전용 선은 안 돼요) |
| 컴퓨터 | 맥이나 윈도우. 프로그램을 넣을 때만 써요. (맥에서 확인했어요) |

보드 뒷면에 적힌 판(Rev)이 다르면 화면이 안 나올 수 있어요. 모니펫, 클짱이와 같은 보드예요.

구매 링크는 제휴 링크예요. 이 링크로 사시면 방구석 테크랩이 소정의 수수료를 받아요. 가격은 똑같아요.

## 보드에 넣기

케이스에 조립하기 **전에** 먼저 넣는 게 편해요.

1. [Arduino IDE](https://www.arduino.cc/en/software)를 설치해요.
2. 설정(Preferences)의 "추가 보드 매니저 URL"에 아래 주소를 넣어요.
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
3. 보드 매니저에서 **esp32** (Espressif Systems)를 설치해요. 3.3.11에서 확인했어요.
4. 라이브러리 매니저에서 **GFX Library for Arduino**를 설치해요. 1.6.7에서 확인했어요.
5. 이 페이지의 초록색 Code 버튼 → Download ZIP으로 받아 압축을 풀고, `sheep_face` 폴더의 `sheep_face.ino`를 열어요.
6. 보드를 USB로 꽂고, 도구(Tools) 메뉴를 이렇게 맞춰요.

   | 메뉴 | 값 |
   |---|---|
   | Board | ESP32S3 Dev Module |
   | USB CDC On Boot | Enabled |
   | Flash Size | 16MB (128Mb) |
   | Partition Scheme | 16M Flash (3MB APP/9.9MB FATFS) |
   | PSRAM | OPI PSRAM |

7. 업로드(→) 버튼을 눌러요. 다 되면 양이 눈을 떠요.

컴퓨터가 보드를 못 찾으면 충전 전용 선일 때가 많아요. 다른 USB-C 선으로 바꿔 보세요.

## 쓰는 법

- **목표 고르기:** "올해 뭐 할래?"를 누르고 모으기, 매일 하기, 끊기, 줄이기 중에서 골라요. 다 골랐으면 가운데 "시작"을 눌러요. 20개까지 맡길 수 있어요.
- **할 일 보기:** 평소에는 얼굴이 보이고, 건드리면 할 일이 나와요. 다 했으면 가운데를 눌러요.
- **다른 목표 보기:** 양옆을 누르거나 옆으로 밀어요.
- **메뉴:** 1초쯤 길게 눌러요. 목표 바꾸기, 기록, 되돌리기가 있어요.
- **화면 방향:** 신경 쓰지 않아도 돼요. 세워 두면 화면이 저절로 바로 서요.

## 알아두기

- 날짜는 프로그램을 넣은 날부터 저절로 세요. 따로 맞출 건 없어요.
- **전원을 빼 두면 그동안은 날짜가 멈춰요.** 계속 꽂아 두고 쓰는 걸 권해요.

## 목표 더하기

`sheep_face/flow.h`의 `GOALS` 맨 뒤에 한 줄을 더하면 돼요. 새 글자가 들어가면 `make_words.py`를 다시 돌려서 `words.h`를 만들어야 해요. (맥 기준, Pretendard 글꼴과 Python의 Pillow가 필요해요)

## 어디에서 왔나요

- 화면은 [Arduino_GFX](https://github.com/moononournation/Arduino_GFX)로 그려요.
- 글자는 [Pretendard](https://github.com/orioncactus/pretendard) 글꼴이에요. 사용 조건은 [LICENSE-Pretendard.txt](LICENSE-Pretendard.txt)에 있어요.
