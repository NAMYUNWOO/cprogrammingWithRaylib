/*
 * ===============================================================================
 * LESSON 01: C Programming & Raylib Fundamentals
 * ===============================================================================
 *
 * 이 레슨에서 배울 내용:
 * 1. C 프로그램의 기본 구조
 * 2. 헤더 파일과 전처리기 지시문
 * 3. 변수와 데이터 타입
 * 4. Raylib 초기화와 종료
 *
 * ===============================================================================
 */

//--------------------------------------------------------------------------------------
// 헤더 파일 포함 (Include header files)
//--------------------------------------------------------------------------------------
#include "raylib.h"      // Raylib 게임 개발 라이브러리
#include "raymath.h"     // Raylib 수학 함수 (Vector2 연산 등)
#include <stdio.h>       // 표준 입출력 (printf, sprintf 등)
#include <stdlib.h>      // 표준 라이브러리 (메모리 할당, 랜덤 등)
#include <math.h>        // 수학 함수 (sin, cos, sqrt 등)

//--------------------------------------------------------------------------------------
// 매크로 정의 (Macro definitions) - 전처리기가 컴파일 전에 치환
//--------------------------------------------------------------------------------------
#define SCREEN_WIDTH    800
#define SCREEN_HEIGHT   600
#define TARGET_FPS      60

// C 언어 TIP: #define은 컴파일 시간에 값을 치환합니다
// 장점: 메모리를 사용하지 않음, 빠른 접근
// 단점: 타입 체크 없음, 디버깅 어려움

//--------------------------------------------------------------------------------------
// 상수 정의 (Constant definitions) - 타입이 있는 상수
//--------------------------------------------------------------------------------------
const float GRAVITY = 500.0f;          // 중력 가속도 (픽셀/초^2)
const float BOUNCE_DAMPING = 0.8f;     // 반발 계수 (0~1)
const float FRICTION = 0.99f;          // 마찰 계수

// C 언어 TIP: const는 타입이 있는 상수입니다
// 장점: 타입 체크, 디버깅 가능
// 단점: 메모리 사용 (매우 작음)

//--------------------------------------------------------------------------------------
// 구조체 정의 (Structure definition) - 관련 데이터를 그룹화
//--------------------------------------------------------------------------------------
typedef struct Ball {
    Vector2 position;       // 위치 (x, y)
    Vector2 velocity;       // 속도 (vx, vy)
    float radius;          // 반지름
    Color color;           // 색상
    bool isActive;         // 활성 상태
} Ball;

// C 언어 TIP: typedef를 사용하면 'struct Ball' 대신 'Ball'만 써도 됩니다

//--------------------------------------------------------------------------------------
// 전역 변수 (Global variables) - 프로그램 전체에서 접근 가능
//--------------------------------------------------------------------------------------
static int g_score = 0;                // 점수 (static = 이 파일에서만 접근 가능)
static float g_gameTime = 0.0f;        // 게임 시간

// C 언어 TIP: static은 변수의 범위를 제한합니다
// - 함수 내: 함수 호출 간 값 유지
// - 파일 레벨: 해당 파일에서만 접근 가능

//--------------------------------------------------------------------------------------
// 함수 프로토타입 선언 (Function prototypes)
//--------------------------------------------------------------------------------------
Ball CreateBall(float x, float y, float radius, Color color);
void UpdateBall(Ball* ball, float deltaTime);
void DrawBall(const Ball* ball);
void DrawUI(void);
void HandleInput(Ball* ball);

// C 언어 TIP: 함수 프로토타입을 먼저 선언하면 함수 정의 순서가 자유로워집니다

//--------------------------------------------------------------------------------------
// main 함수 - 프로그램의 시작점
//--------------------------------------------------------------------------------------
int main(void)
{
    //--------------------------------------------------------------------------------------
    // 초기화 (Initialization)
    //--------------------------------------------------------------------------------------

    // Raylib 윈도우 초기화
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Lesson 01: C & Raylib Fundamentals");

    // FPS 설정 (초당 프레임 수)
    SetTargetFPS(TARGET_FPS);

    // 로깅 레벨 설정 (디버깅용)
    SetTraceLogLevel(LOG_INFO);
    TraceLog(LOG_INFO, "게임이 시작되었습니다!");

    // Ball 생성 (스택에 생성 - 자동 메모리 관리)
    Ball playerBall = CreateBall(
        SCREEN_WIDTH / 2.0f,   // x 위치
        SCREEN_HEIGHT / 2.0f,  // y 위치
        20.0f,                 // 반지름
        RED                    // 색상
    );

    // 여러 개의 공 (배열 사용)
    Ball particles[5];
    for (int i = 0; i < 5; i++) {
        particles[i] = CreateBall(
            GetRandomValue(50, SCREEN_WIDTH - 50),
            GetRandomValue(50, SCREEN_HEIGHT - 50),
            GetRandomValue(5, 15),
            (Color){
                GetRandomValue(100, 255),  // R
                GetRandomValue(100, 255),  // G
                GetRandomValue(100, 255),  // B
                200                         // A (알파/투명도)
            }
        );
    }

    //--------------------------------------------------------------------------------------
    // 게임 루프 (Game Loop)
    //--------------------------------------------------------------------------------------
    while (!WindowShouldClose())    // ESC 키나 창 닫기 버튼 감지
    {
        //--------------------------------------------------------------------------------------
        // 업데이트 (Update)
        //--------------------------------------------------------------------------------------
        float deltaTime = GetFrameTime();  // 이전 프레임과의 시간차 (초 단위)
        g_gameTime += deltaTime;

        // 입력 처리
        HandleInput(&playerBall);

        // 물리 업데이트
        UpdateBall(&playerBall, deltaTime);

        // 파티클 업데이트
        for (int i = 0; i < 5; i++) {
            UpdateBall(&particles[i], deltaTime);
        }

        // 충돌 검사 (플레이어 공과 파티클)
        for (int i = 0; i < 5; i++) {
            if (!particles[i].isActive) continue;

            if (CheckCollisionCircles(
                playerBall.position, playerBall.radius,
                particles[i].position, particles[i].radius))
            {
                // 충돌 시 파티클 비활성화하고 점수 증가
                particles[i].isActive = false;
                g_score += 10;
                TraceLog(LOG_INFO, "충돌! 점수: %d", g_score);

                // 파티클 재생성 (3초 후)
                static float respawnTimer = 0.0f;
                respawnTimer += deltaTime;
                if (respawnTimer > 3.0f) {
                    particles[i] = CreateBall(
                        GetRandomValue(50, SCREEN_WIDTH - 50),
                        50,
                        GetRandomValue(5, 15),
                        BLUE
                    );
                    respawnTimer = 0.0f;
                }
            }
        }

        //--------------------------------------------------------------------------------------
        // 그리기 (Draw)
        //--------------------------------------------------------------------------------------
        BeginDrawing();

            ClearBackground(RAYWHITE);

            // 그리드 배경 (디버깅 도움)
            for (int i = 0; i <= SCREEN_WIDTH; i += 50) {
                DrawLine(i, 0, i, SCREEN_HEIGHT, Fade(LIGHTGRAY, 0.3f));
            }
            for (int i = 0; i <= SCREEN_HEIGHT; i += 50) {
                DrawLine(0, i, SCREEN_WIDTH, i, Fade(LIGHTGRAY, 0.3f));
            }

            // 바닥 표시
            DrawRectangle(0, SCREEN_HEIGHT - 5, SCREEN_WIDTH, 5, DARKGRAY);

            // 파티클 그리기
            for (int i = 0; i < 5; i++) {
                if (particles[i].isActive) {
                    DrawBall(&particles[i]);
                }
            }

            // 플레이어 공 그리기
            DrawBall(&playerBall);

            // UI 그리기
            DrawUI();

        EndDrawing();
    }

    //--------------------------------------------------------------------------------------
    // 정리 (De-Initialization)
    //--------------------------------------------------------------------------------------
    TraceLog(LOG_INFO, "게임 종료. 최종 점수: %d", g_score);
    CloseWindow();

    return 0;  // 프로그램 정상 종료 (0 = 성공)
}

//--------------------------------------------------------------------------------------
// 함수 구현 (Function implementations)
//--------------------------------------------------------------------------------------

// Ball 생성 함수 - 구조체를 초기화하고 반환
Ball CreateBall(float x, float y, float radius, Color color)
{
    Ball ball = {
        .position = (Vector2){x, y},      // C99 지정 초기화
        .velocity = (Vector2){0, 0},
        .radius = radius,
        .color = color,
        .isActive = true
    };

    // 초기 속도를 랜덤하게 설정
    ball.velocity.x = GetRandomValue(-100, 100);
    ball.velocity.y = GetRandomValue(-200, 0);  // 위쪽으로

    return ball;  // 구조체 복사본 반환
}

// Ball 업데이트 함수 - 포인터를 받아 원본 수정
void UpdateBall(Ball* ball, float deltaTime)
{
    // NULL 체크 (방어적 프로그래밍)
    if (ball == NULL || !ball->isActive) return;

    // 중력 적용 (가속도)
    ball->velocity.y += GRAVITY * deltaTime;

    // 속도에 따른 위치 업데이트
    ball->position = Vector2Add(
        ball->position,
        Vector2Scale(ball->velocity, deltaTime)
    );

    // 바닥 충돌
    if (ball->position.y + ball->radius > SCREEN_HEIGHT - 5) {
        ball->position.y = SCREEN_HEIGHT - 5 - ball->radius;
        ball->velocity.y = -ball->velocity.y * BOUNCE_DAMPING;

        // 작은 바운스는 멈춤 (무한 바운스 방지)
        if (fabs(ball->velocity.y) < 50.0f) {
            ball->velocity.y = 0;
        }
    }

    // 천장 충돌
    if (ball->position.y - ball->radius < 0) {
        ball->position.y = ball->radius;
        ball->velocity.y = -ball->velocity.y * BOUNCE_DAMPING;
    }

    // 좌우 벽 충돌
    if (ball->position.x - ball->radius < 0) {
        ball->position.x = ball->radius;
        ball->velocity.x = -ball->velocity.x * BOUNCE_DAMPING;
    }
    if (ball->position.x + ball->radius > SCREEN_WIDTH) {
        ball->position.x = SCREEN_WIDTH - ball->radius;
        ball->velocity.x = -ball->velocity.x * BOUNCE_DAMPING;
    }

    // 마찰력 적용 (공기 저항)
    ball->velocity = Vector2Scale(ball->velocity, FRICTION);
}

// Ball 그리기 함수 - const 포인터 (읽기 전용)
void DrawBall(const Ball* ball)
{
    if (ball == NULL || !ball->isActive) return;

    // 그림자 효과
    DrawCircle(
        (int)ball->position.x + 3,
        (int)ball->position.y + 3,
        ball->radius,
        Fade(BLACK, 0.3f)
    );

    // 공 본체
    DrawCircleV(ball->position, ball->radius, ball->color);

    // 하이라이트 효과
    DrawCircle(
        (int)(ball->position.x - ball->radius * 0.3f),
        (int)(ball->position.y - ball->radius * 0.3f),
        ball->radius * 0.3f,
        Fade(WHITE, 0.5f)
    );

    // 디버그 모드 (D키 누르면 속도 벡터 표시)
    if (IsKeyDown(KEY_D)) {
        Vector2 endPos = Vector2Add(
            ball->position,
            Vector2Scale(ball->velocity, 0.1f)
        );
        DrawLineEx(ball->position, endPos, 2.0f, GREEN);

        // 속도 텍스트
        char velText[64];
        sprintf(velText, "v:(%.0f,%.0f)", ball->velocity.x, ball->velocity.y);
        DrawText(velText,
            (int)ball->position.x + ball->radius + 5,
            (int)ball->position.y,
            10,
            GREEN
        );
    }
}

// UI 그리기 함수
void DrawUI(void)
{
    // 제목과 정보
    DrawText("C & Raylib - Lesson 01", 10, 10, 24, DARKBLUE);
    DrawText("물리 시뮬레이션과 상호작용", 10, 40, 16, DARKGRAY);

    // 컨트롤 설명
    DrawRectangle(10, 80, 250, 140, Fade(LIGHTGRAY, 0.3f));
    DrawRectangleLines(10, 80, 250, 140, DARKGRAY);
    DrawText("조작법:", 20, 90, 16, BLACK);
    DrawText("← → : 좌우 이동", 20, 110, 14, DARKGRAY);
    DrawText("SPACE : 점프", 20, 130, 14, DARKGRAY);
    DrawText("R : 리셋", 20, 150, 14, DARKGRAY);
    DrawText("D : 디버그 모드", 20, 170, 14, DARKGRAY);
    DrawText("ESC : 종료", 20, 190, 14, DARKGRAY);

    // 게임 상태
    char scoreText[64];
    sprintf(scoreText, "점수: %d", g_score);
    DrawText(scoreText, SCREEN_WIDTH - 150, 10, 20, DARKGREEN);

    char timeText[64];
    sprintf(timeText, "시간: %.1f초", g_gameTime);
    DrawText(timeText, SCREEN_WIDTH - 150, 40, 16, DARKGRAY);

    // FPS 표시
    DrawFPS(SCREEN_WIDTH - 100, SCREEN_HEIGHT - 30);

    // C 언어 학습 팁 (화면 하단)
    static int tipIndex = 0;
    const char* tips[] = {
        "TIP: 포인터는 메모리 주소를 저장하는 변수입니다",
        "TIP: & 연산자는 변수의 주소를 가져옵니다",
        "TIP: * 연산자는 포인터가 가리키는 값을 가져옵니다",
        "TIP: -> 연산자는 포인터를 통해 구조체 멤버에 접근합니다",
        "TIP: const는 값을 변경할 수 없게 만듭니다"
    };

    if (IsKeyPressed(KEY_TAB)) {
        tipIndex = (tipIndex + 1) % 5;
    }

    DrawRectangle(0, SCREEN_HEIGHT - 40, SCREEN_WIDTH, 40, Fade(BLACK, 0.8f));
    DrawText(tips[tipIndex], 10, SCREEN_HEIGHT - 30, 14, YELLOW);
    DrawText("TAB: 다음 팁", SCREEN_WIDTH - 100, SCREEN_HEIGHT - 30, 12, GRAY);
}

// 입력 처리 함수
void HandleInput(Ball* ball)
{
    if (ball == NULL) return;

    // 좌우 이동
    const float moveSpeed = 300.0f;  // 픽셀/초

    if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) {
        ball->velocity.x -= moveSpeed * GetFrameTime();
    }
    if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) {
        ball->velocity.x += moveSpeed * GetFrameTime();
    }

    // 점프 (바닥에 있을 때만)
    bool isOnGround = (ball->position.y >= SCREEN_HEIGHT - ball->radius - 10);

    if (IsKeyPressed(KEY_SPACE) && isOnGround) {
        ball->velocity.y = -400.0f;  // 점프 속도
        TraceLog(LOG_INFO, "점프!");
    }

    // 리셋
    if (IsKeyPressed(KEY_R)) {
        ball->position = (Vector2){SCREEN_WIDTH / 2.0f, SCREEN_HEIGHT / 2.0f};
        ball->velocity = (Vector2){0, 0};
        g_score = 0;
        TraceLog(LOG_INFO, "게임 리셋!");
    }
}
