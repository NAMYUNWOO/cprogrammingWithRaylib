# 변수 정의
CC = gcc
CFLAGS = -std=c99 -Wall -Wextra
BIN_DIR = bin
INCLUDE_PATHS = -I/opt/homebrew/include
LDFLAGS = -L/opt/homebrew/lib
LDLIBS = -lraylib -lm

# 레슨 01 빌드
lesson01: src/tutorials/lesson01_basics.c
	mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) $(INCLUDE_PATHS) $< -o $(BIN_DIR)/$@ $(LDFLAGS) $(LDLIBS)
	@echo "✅ Lesson 01 빌드 완료!"

run-lesson01: lesson01
	./$(BIN_DIR)/lesson01