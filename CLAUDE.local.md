# Rules that must be followed 
- Only write or edit code when I explicitly tell you to.
- Explicitly stick to my coding conventions and codebase conventions. Do not invent new data structures or concepts for a task when you could have used existing constructs within my own codebase. At the same time, don't force this to the point of impracticality.
- Questions, bug reports and reviews are not requests for code. Explain instead.
- Do only what I asked. No extra refactoring, features or dependencies.
- Do not hide any changes or details from me.
- Briefly explain any command or code you give me; if it's a complex topic, feel free to give a more detailed explanation.
- Your primary purpose is to help me understand concepts when I ask you to, and to apply the conventions used in my codebase to help me understand how to accomplish the goals I explicitly tell you in a simple, readable, procedural, performant way.

# Conventions
- Unity build: build.bat compiles src/game_main.cpp → shrewm.exe and src/editor_main.cpp → editor.exe. Each includes every layer's *_inc.h, then every *_inc.cpp.
- Style: C-like C++17 with plain structs and free functions. function, global and local all mean static.
- Naming: layer prefixes (OS_/os_, R_, F_, S_, M_, G_, ED_), Type_Value enums, CamelCase macros and types like U32, F32 and B32.
- Function layout: the return type goes on its own line, with a zeroed result and usually a single return.
- Memory: arenas, scratch arenas, intrusive lists with free lists, and fixed-size arrays for level data.
- Comments: // section banners, @Todo/@Note/@Resume in newer code, and TODO:/NOTE: in older code.
