#include "raylib.h"
#include <iostream>
#include "game/ConfigParser.h"

int main(void) {
    auto config = ConfigParser::parseFile("../../game/Demo/DemoGoalFootballEnglish.cfg");
    if (config) {
        std::cout << "Successfully parsed config. Root children count: " << config->children.size() << std::endl;
        for(auto& child : config->children) {
            std::cout << "Root Block Name: " << child->name << std::endl;
        }
    } else {
        std::cout << "Failed to parse DemoGoalFootballEnglish.cfg" << std::endl;
    }

    InitWindow(1280, 720, "VisionViewer Rebuild (C++)");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        DrawText("VisionViewer Lexer initialized via Raylib", 300, 300, 20, BLACK);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
