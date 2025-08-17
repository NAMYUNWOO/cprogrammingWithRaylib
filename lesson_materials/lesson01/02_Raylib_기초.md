# Raylib 기초

## 1. Raylib 소개

### 1.1 Raylib이란?
- **간단하고 사용하기 쉬운** 게임 개발 라이브러리
- C언어로 작성되었으며, 다양한 언어 바인딩 제공
- **교육 목적**에 최적화 (초보자 친화적)
- 크로스 플랫폼 지원 (Windows, macOS, Linux, Web, Android 등)
- 외부 의존성 최소화

### 1.2 주요 특징
- 단순한 API 설계
- 하드웨어 가속 (OpenGL)
- 풍부한 예제와 문서
- 작은 실행 파일 크기
- 무료 오픈소스 (zlib 라이선스)

## 2. Raylib 프로그램 구조

### 2.1 기본 템플릿
```c
#include "raylib.h"

int main(void)
{
    // 초기화
    InitWindow(800, 600, "Window Title");
    SetTargetFPS(60);
    
    // 게임 루프
    while (!WindowShouldClose())
    {
        // 업데이트
        // TODO: 게임 로직 업데이트
        
        // 그리기
        BeginDrawing();
            ClearBackground(RAYWHITE);
            // TODO: 게임 그리기
        EndDrawing();
    }
    
    // 정리
    CloseWindow();
    
    return 0;
}
```

### 2.2 게임 루프 이해
```
┌─────────────────────────────────┐
│         게임 루프 시작           │
└────────────┬────────────────────┘
             │
             ▼
┌─────────────────────────────────┐
│     WindowShouldClose() ?        │──Yes──> 종료
└────────────┬────────────────────┘
             │ No
             ▼
┌─────────────────────────────────┐
│        입력 처리 (Input)         │
└────────────┬────────────────────┘
             │
             ▼
┌─────────────────────────────────┐
│       업데이트 (Update)          │
└────────────┬────────────────────┘
             │
             ▼
┌─────────────────────────────────┐
│        그리기 (Draw)             │
└────────────┬────────────────────┘
             │
             └──────────┐
                        │
                        ▼
                   다음 프레임
```

## 3. 윈도우 관리

### 3.1 윈도우 생성과 설정
```c
// 윈도우 초기화
InitWindow(800, 600, "My Game");

// 윈도우 설정
SetWindowTitle("New Title");
SetWindowSize(1024, 768);
SetWindowPosition(100, 100);
ToggleFullscreen();              // F11 키와 동일

// 윈도우 상태 확인
if (IsWindowReady()) { }         // 윈도우 준비 완료?
if (IsWindowFullscreen()) { }    // 전체화면 모드?
if (IsWindowMinimized()) { }     // 최소화 상태?

// 화면 크기 가져오기
int width = GetScreenWidth();
int height = GetScreenHeight();
```

### 3.2 FPS 관리
```c
// 목표 FPS 설정 (기본값: 60)
SetTargetFPS(60);

// 현재 FPS 확인
int fps = GetFPS();

// 프레임 시간 (델타 타임)
float deltaTime = GetFrameTime();  // 초 단위

// FPS 표시
DrawFPS(10, 10);  // 좌측 상단에 FPS 표시
```

## 4. 기본 그리기

### 4.1 색상 시스템
```c
// 미리 정의된 색상
Color colors[] = {
    WHITE, BLACK, RED, GREEN, BLUE,
    YELLOW, ORANGE, PINK, PURPLE,
    LIGHTGRAY, GRAY, DARKGRAY,
    RAYWHITE  // 기본 배경색
};

// 커스텀 색상 (RGBA)
Color customColor = {255, 128, 0, 255};  // 주황색
Color transparent = {255, 0, 0, 128};    // 반투명 빨강

// 색상 페이드
Color faded = Fade(RED, 0.5f);  // 50% 투명도

// 색상 변환
Color color = GetColor(0xFF0000FF);  // 16진수 -> Color
```

### 4.2 기본 도형
```c
// 선
DrawLine(x1, y1, x2, y2, color);
DrawLineEx(startPos, endPos, thickness, color);

// 원
DrawCircle(centerX, centerY, radius, color);
DrawCircleLines(centerX, centerY, radius, color);  // 윤곽선만

// 사각형
DrawRectangle(x, y, width, height, color);
DrawRectangleLines(x, y, width, height, color);   // 윤곽선만
DrawRectangleRounded(rect, roundness, segments, color);  // 둥근 모서리

// 삼각형
DrawTriangle(v1, v2, v3, color);

// 다각형
DrawPoly(center, sides, radius, rotation, color);
```

### 4.3 그리기 순서와 레이어
```c
BeginDrawing();
    ClearBackground(RAYWHITE);
    
    // 1. 배경 레이어
    DrawRectangle(0, 0, 800, 600, SKYBLUE);
    
    // 2. 중간 레이어
    DrawCircle(400, 300, 50, GREEN);
    
    // 3. 전경 레이어
    DrawText("Hello", 10, 10, 20, BLACK);
    
    // 나중에 그린 것이 위에 표시됨
EndDrawing();
```

## 5. 텍스트 렌더링

### 5.1 기본 텍스트
```c
// 간단한 텍스트 그리기
DrawText("Hello World", x, y, fontSize, color);

// 포맷된 텍스트
DrawText(TextFormat("Score: %d", score), 10, 10, 20, BLACK);

// 텍스트 측정
int width = MeasureText("Hello", fontSize);
Vector2 size = MeasureTextEx(font, "Hello", fontSize, spacing);
```

### 5.2 폰트 작업
```c
// 기본 폰트 사용
DrawText("Default Font", 10, 10, 20, BLACK);

// 커스텀 폰트 로드
Font myFont = LoadFont("assets/myfont.ttf");
DrawTextEx(myFont, "Custom Font", position, fontSize, spacing, color);

// 폰트 해제
UnloadFont(myFont);
```

## 6. 입력 처리

### 6.1 키보드 입력
```c
// 키 상태 확인
if (IsKeyDown(KEY_RIGHT)) {       // 키를 누르고 있는 동안
    player.x += speed * deltaTime;
}

if (IsKeyPressed(KEY_SPACE)) {    // 키를 눌렀을 때 (1회)
    Jump();
}

if (IsKeyReleased(KEY_ENTER)) {   // 키를 뗐을 때
    ConfirmAction();
}

// 문자 입력
int key = GetCharPressed();
if (key >= 32 && key <= 126) {    // 출력 가능한 ASCII
    inputText[textLength++] = (char)key;
}
```

### 6.2 마우스 입력
```c
// 마우스 위치
Vector2 mousePos = GetMousePosition();
int mouseX = GetMouseX();
int mouseY = GetMouseY();

// 마우스 버튼
if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
    // 마우스 왼쪽 버튼 누르는 동안
}

if (IsMouseButtonPressed(MOUSE_RIGHT_BUTTON)) {
    // 마우스 오른쪽 버튼 클릭
}

// 마우스 휠
float wheel = GetMouseWheelMove();
if (wheel != 0) {
    zoom += wheel * 0.1f;
}

// 마우스 커서
HideCursor();      // 커서 숨기기
ShowCursor();      // 커서 보이기
```

## 7. Vector2와 수학

### 7.1 Vector2 기본
```c
#include "raymath.h"  // Vector2 연산용

// Vector2 생성
Vector2 position = {100, 200};
Vector2 velocity = {0, 0};

// Vector2 연산
Vector2 sum = Vector2Add(v1, v2);           // 덧셈
Vector2 diff = Vector2Subtract(v1, v2);     // 뺄셈
Vector2 scaled = Vector2Scale(v, 2.0f);     // 스칼라 곱
float length = Vector2Length(v);            // 벡터 길이
Vector2 normalized = Vector2Normalize(v);   // 정규화

// 거리 계산
float distance = Vector2Distance(pos1, pos2);

// 각도 계산
float angle = Vector2Angle(v1, v2);
```

### 7.2 유용한 수학 함수
```c
// Raylib 수학 함수
float lerped = Lerp(start, end, amount);    // 선형 보간
int clamped = Clamp(value, min, max);       // 범위 제한
float wrapped = Wrap(value, min, max);      // 순환

// 랜덤
int random = GetRandomValue(min, max);      // 정수 랜덤
SetRandomSeed(12345);                       // 시드 설정
```

## 8. 충돌 감지

### 8.1 기본 충돌
```c
// 원 충돌
bool collision = CheckCollisionCircles(
    center1, radius1,
    center2, radius2
);

// 사각형 충돌
Rectangle rect1 = {x1, y1, width1, height1};
Rectangle rect2 = {x2, y2, width2, height2};
bool collision = CheckCollisionRecs(rect1, rect2);

// 원-사각형 충돌
bool collision = CheckCollisionCircleRec(center, radius, rect);

// 점-원 충돌
bool collision = CheckCollisionPointCircle(point, center, radius);

// 점-사각형 충돌
bool collision = CheckCollisionPointRec(point, rect);
```

### 8.2 충돌 처리 예제
```c
// 공과 벽 충돌
if (ball.position.x - ball.radius < 0 || 
    ball.position.x + ball.radius > screenWidth) {
    ball.velocity.x = -ball.velocity.x;  // 반사
}

// 플레이어와 아이템 충돌
for (int i = 0; i < itemCount; i++) {
    if (CheckCollisionCircles(player.pos, player.radius,
                             items[i].pos, items[i].radius)) {
        CollectItem(i);
        items[i].active = false;
    }
}
```

## 9. 시간과 타이머

### 9.1 시간 관리
```c
// 프레임 시간 (델타 타임)
float deltaTime = GetFrameTime();

// 위치 업데이트 (프레임 독립적)
position.x += velocity.x * deltaTime;
position.y += velocity.y * deltaTime;

// 게임 시간 누적
static float gameTime = 0.0f;
gameTime += deltaTime;

// 프로그램 실행 시간 (초)
double time = GetTime();
```

### 9.2 타이머 구현
```c
// 간단한 타이머
typedef struct Timer {
    float lifetime;
    float currentTime;
    bool active;
} Timer;

void UpdateTimer(Timer* timer, float deltaTime) {
    if (!timer->active) return;
    
    timer->currentTime += deltaTime;
    if (timer->currentTime >= timer->lifetime) {
        timer->active = false;
        // 타이머 완료 이벤트
    }
}

// 쿨다운 타이머
static float attackCooldown = 0.0f;
if (IsKeyPressed(KEY_SPACE) && attackCooldown <= 0) {
    Attack();
    attackCooldown = 1.0f;  // 1초 쿨다운
}
attackCooldown -= deltaTime;
```

## 10. 오디오

### 10.1 오디오 초기화
```c
// 오디오 디바이스 초기화
InitAudioDevice();

// 사운드 로드
Sound sound = LoadSound("sound.wav");
Music music = LoadMusicStream("music.mp3");

// 재생
PlaySound(sound);
PlayMusicStream(music);

// 음악 업데이트 (게임 루프에서)
UpdateMusicStream(music);

// 정리
UnloadSound(sound);
UnloadMusicStream(music);
CloseAudioDevice();
```

### 10.2 오디오 제어
```c
// 볼륨 조절
SetSoundVolume(sound, 0.5f);      // 50% 볼륨
SetMusicVolume(music, 0.8f);

// 재생 제어
PauseMusicStream(music);
ResumeMusicStream(music);
StopMusicStream(music);

// 상태 확인
if (IsMusicStreamPlaying(music)) {
    // 음악 재생 중
}
```

## 11. 디버깅 도구

### 11.1 로깅
```c
// 로그 레벨 설정
SetTraceLogLevel(LOG_INFO);

// 로그 메시지
TraceLog(LOG_INFO, "게임 시작");
TraceLog(LOG_WARNING, "리소스 로드 실패: %s", filename);
TraceLog(LOG_ERROR, "치명적 오류 발생!");

// 로그 레벨
// LOG_ALL, LOG_TRACE, LOG_DEBUG, LOG_INFO, 
// LOG_WARNING, LOG_ERROR, LOG_FATAL, LOG_NONE
```

### 11.2 디버그 그리기
```c
// 디버그 모드 토글
static bool debugMode = false;
if (IsKeyPressed(KEY_F1)) {
    debugMode = !debugMode;
}

if (debugMode) {
    // 충돌 박스 표시
    DrawRectangleLines(hitbox.x, hitbox.y, 
                      hitbox.width, hitbox.height, RED);
    
    // 벡터 시각화
    DrawLineEx(position, 
              Vector2Add(position, velocity), 
              2, GREEN);
    
    // 정보 표시
    DrawText(TextFormat("Pos: %.1f, %.1f", 
            position.x, position.y), 10, 30, 10, GREEN);
}
```

## 12. 실용 예제

### 12.1 바운싱 볼
```c
typedef struct Ball {
    Vector2 position;
    Vector2 velocity;
    float radius;
    Color color;
} Ball;

void UpdateBall(Ball* ball, float deltaTime) {
    // 위치 업데이트
    ball->position.x += ball->velocity.x * deltaTime;
    ball->position.y += ball->velocity.y * deltaTime;
    
    // 중력
    ball->velocity.y += 500.0f * deltaTime;
    
    // 바닥 충돌
    if (ball->position.y + ball->radius > GetScreenHeight()) {
        ball->position.y = GetScreenHeight() - ball->radius;
        ball->velocity.y = -ball->velocity.y * 0.8f;  // 반발
    }
    
    // 벽 충돌
    if (ball->position.x - ball->radius < 0 || 
        ball->position.x + ball->radius > GetScreenWidth()) {
        ball->velocity.x = -ball->velocity.x;
    }
}

void DrawBall(const Ball* ball) {
    DrawCircleV(ball->position, ball->radius, ball->color);
}
```

### 12.2 간단한 플레이어 이동
```c
typedef struct Player {
    Vector2 position;
    float speed;
    float radius;
} Player;

void UpdatePlayer(Player* player, float deltaTime) {
    Vector2 movement = {0, 0};
    
    // 8방향 이동
    if (IsKeyDown(KEY_W)) movement.y -= 1;
    if (IsKeyDown(KEY_S)) movement.y += 1;
    if (IsKeyDown(KEY_A)) movement.x -= 1;
    if (IsKeyDown(KEY_D)) movement.x += 1;
    
    // 대각선 이동 정규화
    if (movement.x != 0 && movement.y != 0) {
        movement = Vector2Normalize(movement);
    }
    
    // 위치 업데이트
    player->position.x += movement.x * player->speed * deltaTime;
    player->position.y += movement.y * player->speed * deltaTime;
    
    // 화면 경계 제한
    player->position.x = Clamp(player->position.x, 
                               player->radius, 
                               GetScreenWidth() - player->radius);
    player->position.y = Clamp(player->position.y, 
                               player->radius, 
                               GetScreenHeight() - player->radius);
}
```

## 13. 성능 최적화 팁

### 13.1 그리기 최적화
```c
// 화면 밖 객체 제외
if (object.x + object.width < 0 || object.x > screenWidth ||
    object.y + object.height < 0 || object.y > screenHeight) {
    return;  // 그리지 않음
}

// 텍스처 배칭
BeginTextureMode(renderTexture);
    // 여러 객체를 한 번에 그리기
EndTextureMode();
```

### 13.2 업데이트 최적화
```c
// 비활성 객체 건너뛰기
for (int i = 0; i < MAX_OBJECTS; i++) {
    if (!objects[i].active) continue;
    UpdateObject(&objects[i], deltaTime);
}

// 거리 기반 업데이트
float distSq = Vector2LengthSqr(Vector2Subtract(obj.pos, player.pos));
if (distSq < UPDATE_RANGE * UPDATE_RANGE) {
    UpdateObject(&obj, deltaTime);
}
```

## 📚 추가 자료
- [Raylib 공식 문서](https://www.raylib.com/)
- [Raylib 치트시트](https://www.raylib.com/cheatsheet/cheatsheet.html)
- [Raylib 예제](https://github.com/raysan5/raylib/tree/master/examples)

## ✅ 체크포인트
- [ ] Raylib 윈도우를 생성할 수 있나요?
- [ ] 게임 루프의 구조를 이해했나요?
- [ ] 기본 도형을 그릴 수 있나요?
- [ ] 키보드와 마우스 입력을 처리할 수 있나요?
- [ ] 충돌 감지를 구현할 수 있나요?
- [ ] 델타 타임을 활용한 움직임을 구현할 수 있나요?