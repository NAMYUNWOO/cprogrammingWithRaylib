# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Learning Objectives

This project is designed to help achieve the following learning goals:
1. **Learn C programming** through practical raylib projects
2. **Master the raylib framework** for game and multimedia development
3. **Expand knowledge to diverse programming fields** including graphics, physics, audio, and system programming

## Important: Raylib Documentation Access

**CRITICAL REQUIREMENT**: When teaching or explaining raylib APIs, you MUST use the context7 MCP to access the latest official raylib documentation:
- To get raylib documentation: `upstash-context-7-mcp get-library-docs /raysan5/raylib`
- For specific queries: `upstash-context-7-mcp get-library-docs raysan5/raylib {your question}`
- Search for features/patterns in `examples/`

Always reference the official documentation to ensure accuracy and provide the most up-to-date information about raylib APIs, functions, and best practices.

## Project Overview

This is a raylib study project containing tutorials and extensive examples for learning game development with raylib. The project consists of:
- Custom tutorials in `src/tutorials/` (Korean language with C fundamentals)
- Complete raylib examples collection in `examples/` directory
- Comprehensive example categories: core, shapes, textures, text, models, shaders, audio, and others

## Build Commands

### Building Tutorials
```bash
# Build lesson 01 (C & Raylib fundamentals)
make lesson01

# Run lesson 01
make run-lesson01
```

### Building Examples
```bash
# Build all examples (from examples/ directory)
cd examples && make

# Build specific module examples
cd examples && make core      # Core functionality examples
cd examples && make shapes    # Shape drawing examples
cd examples && make textures  # Texture handling examples
cd examples && make models    # 3D models examples
cd examples && make shaders   # Shader examples
cd examples && make audio     # Audio examples

# Build individual example (from examples/ directory)
cd examples && make core/core_basic_window
```

## Project Architecture

### Key Directories
- `/src/tutorials/` - Custom tutorial lessons with detailed Korean comments explaining C programming and raylib concepts
- `/examples/` - Official raylib examples organized by category (150+ examples)
- `/bin/` - Output directory for compiled binaries
- `/assets/` - Game assets (fonts, etc.)

### Platform Configuration
The project is configured for macOS with Homebrew-installed raylib:
- Include path: `/opt/homebrew/include`
- Library path: `/opt/homebrew/lib`
- Compiler flags: `-std=c99 -Wall -Wextra`

## Development Guidelines

### When Working with Tutorials
- Maintain Korean language comments for educational content
- Follow existing code structure with clear sections
- Include detailed explanations of C programming concepts
- Add interactive elements to demonstrate concepts

### Creating Lesson Materials
**ROLE**: Generate comprehensive lesson materials when tutorial source files are analyzed or when materials are lost/needed.

#### Automatic Material Generation Process:
1. **When analyzing tutorial files** (`src/tutorials/lesson*.c`):
   - Automatically create corresponding lesson materials in `lesson_materials/lesson##/`
   - Generate complete documentation set without being asked

2. **Documentation Structure** (All in Korean):
   - `README.md` - Lesson overview, learning objectives, build instructions
   - `01_C언어_기초.md` - C programming concepts with examples
   - `02_Raylib_기초.md` - Raylib API usage and patterns
   - `03_실습_가이드.md` - Step-by-step practice guide with exercises

3. **Content Requirements**:
   - Extract concepts from code comments and structure
   - Provide graduated difficulty exercises (초급/중급/고급)
   - Include debugging tips and common problems
   - Add interactive challenges and modifications
   - Create visual diagrams using text/ASCII art when helpful

4. **Quality Standards**:
   - Use clear, beginner-friendly Korean language
   - Include working code snippets from the source
   - Provide line number references to source code
   - Add checkpoints for self-assessment
   - Include links to relevant examples in `examples/` directory

### Notion Integration for Lesson Materials
**IMPORTANT**: When creating or updating lesson materials, synchronize with Notion documentation:
- Use `smithery-notion` MCP server to access and update lesson pages
- Search for existing lesson pages: `mcp__smithery-notion__search` with lesson number/title
- Update lesson content after code changes: `mcp__smithery-notion__update-block` or `mcp__smithery-notion__append-block-children`
- Create new lesson pages when adding tutorials: `mcp__smithery-notion__create-page`
- Maintain consistency between code comments and Notion documentation
- Include code snippets, explanations, and learning objectives in Notion pages

### When Working with Examples
- Examples use standard raylib patterns and conventions
- Each example is self-contained with its own resources
- Examples range from 1-4 star difficulty levels
- Resource files are in respective `resources/` subdirectories

