/**
 * ============================================================================
 * TUTORIAL 2: CINEMÁTICA 3D EMPLEANDO EASING Y FMODF
 * ============================================================================
 * Temas cubiertos:
 *   1. Movimiento Lineal Cíclico (LERP + fmodf)   -> Velocidad constante (MRU)
 *   2. Movimiento Suavizado (Easing Smoothstep)   -> Aceleración y frenado
 *   3. Movimiento Oscilatorio (M.A.S. con sinf)   -> Vaivén armónico simple
 *   4. Movimiento Orbital (M.C.U. con cosf/sinf)  -> Trayectoria circular XZ
 *
 * Controles:
 *   - Teclas [1] a [4]  : Aislar una cinemática específica (reinicia t = 0)
 *   - Tecla [5]         : Mostrar las 4 cinemáticas simultáneamente
 *   - Flechas IZQ / DER : Orbitar cámara horizontalmente
 *   - Flechas ARR / ABA : Acercar / Alejar cámara (Zoom orbital)
 *   - Teclas W / S      : Subir / Bajar altura de cámara
 * ============================================================================
 */

#include "raylib.h"
#include <math.h>

int main(void)
{
    const int screenWidth = 1024;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Tutorial 2: Cinematica 3D (Lineal, Easing, Oscilatorio y Orbital)");
    SetTargetFPS(60);

    // Configuración de cámara 3D
    Camera3D cam = { 0 };
    cam.position = { 0.0f, 11.0f, 22.0f };
    cam.target   = { 0.0f, 1.0f, 0.0f };
    cam.up       = { 0.0f, 1.0f, 0.0f };
    cam.fovy     = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    // Parámetros de cámara orbital (basados en camara.cpp)
    float camRadio  = 22.0f;
    float camAngulo = 1.5708f; // Vista frontal inicial
    float camAltura = 11.0f;

    int escena = 5; // 5 = Vista comparativa simultánea de las 4 cinemáticas
    float t = 0.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        t += dt;

        // --------------------------------------------------------------------
        // 1. CONTROLES DE CÁMARA ORBITAL
        // --------------------------------------------------------------------
        if (IsKeyDown(KEY_LEFT))  camAngulo -= 1.5f * dt;
        if (IsKeyDown(KEY_RIGHT)) camAngulo += 1.5f * dt;
        if (IsKeyDown(KEY_UP))    camRadio = fmaxf(6.0f, camRadio - 12.0f * dt);
        if (IsKeyDown(KEY_DOWN))  camRadio = fminf(45.0f, camRadio + 12.0f * dt);
        if (IsKeyDown(KEY_W))     camAltura += 8.0f * dt;
        if (IsKeyDown(KEY_S))     camAltura = fmaxf(1.0f, camAltura - 8.0f * dt);

        cam.position.x = cosf(camAngulo) * camRadio;
        cam.position.z = sinf(camAngulo) * camRadio;
        cam.position.y = camAltura;

        // --------------------------------------------------------------------
        // 2. SELECTOR DE ESCENA CINEMÁTICA
        // --------------------------------------------------------------------
        if (IsKeyPressed(KEY_ONE))   { escena = 1; t = 0.0f; }
        if (IsKeyPressed(KEY_TWO))   { escena = 2; t = 0.0f; }
        if (IsKeyPressed(KEY_THREE)) { escena = 3; t = 0.0f; }
        if (IsKeyPressed(KEY_FOUR))  { escena = 4; t = 0.0f; }
        if (IsKeyPressed(KEY_FIVE))  { escena = 5; }

        // --------------------------------------------------------------------
        // 3. CÁLCULOS DE LAS 4 CINEMÁTICAS
        // --------------------------------------------------------------------
        // (1) LINEAL CON FMODF: Progreso normalizado u en [0.0, 1.0)
        float uLineal = fmodf(t * 0.4f, 1.0f);
        float x1Inicio = (escena == 5) ? -10.5f : -4.0f;
        float x1Fin    = (escena == 5) ?  -6.5f :  4.0f;
        float posX1    = x1Inicio + (x1Fin - x1Inicio) * uLineal;

        // (2) EASING SMOOTHSTEP: S(u) = 3u^2 - 2u^3 (acelera y frena suavemente)
        float uEase = fmodf(t * 0.4f, 1.0f);
        float ease  = uEase * uEase * (3.0f - 2.0f * uEase);
        float x2Inicio = (escena == 5) ? -4.5f : -4.0f;
        float x2Fin    = (escena == 5) ? -0.5f :  4.0f;
        float posX2    = x2Inicio + (x2Fin - x2Inicio) * ease;

        // (3) OSCILATORIO (M.A.S.): x(t) = offset + A * sin(w * t)
        float amplitud = (escena == 5) ? 2.0f : 4.5f;
        float centroOsc = (escena == 5) ? 3.5f : 0.0f;
        float posX3 = centroOsc + sinf(t * 2.5f) * amplitud;

        // (4) ORBITAL (M.C.U.): x = cx + R*cos(w*t), z = cz + R*sin(w*t)
        float centroOrbX = (escena == 5) ? 9.5f : 0.0f;
        float radioOrb   = (escena == 5) ? 2.2f : 4.5f;
        float anguloOrb  = 2.2f * t;
        float posX4      = centroOrbX + radioOrb * cosf(anguloOrb);
        float posZ4      = radioOrb * sinf(anguloOrb);

        // --------------------------------------------------------------------
        // 4. RENDERIZADO DE LA ESCENA 3D
        // --------------------------------------------------------------------
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(cam);
            DrawGrid(30, 1.0f);

            // --- 1. CUBO: Movimiento Lineal (LERP + fmodf) ---
            if (escena == 1 || escena == 5)
            {
                DrawLine3D({ x1Inicio, 1.0f, 0.0f }, { x1Fin, 1.0f, 0.0f }, DARKBLUE);
                DrawSphere({ x1Inicio, 1.0f, 0.0f }, 0.15f, GRAY);
                DrawSphere({ x1Fin, 1.0f, 0.0f }, 0.15f, RED);

                DrawCube({ posX1, 1.0f, 0.0f }, 1.2f, 1.2f, 1.2f, SKYBLUE);
                DrawCubeWires({ posX1, 1.0f, 0.0f }, 1.21f, 1.21f, 1.21f, DARKBLUE);
            }

            // --- 2. ESFERA: Aceleración/Desaceleración (Easing Smoothstep) ---
            if (escena == 2 || escena == 5)
            {
                DrawLine3D({ x2Inicio, 1.0f, 0.0f }, { x2Fin, 1.0f, 0.0f }, DARKGREEN);
                DrawSphere({ x2Inicio, 1.0f, 0.0f }, 0.15f, GRAY);
                DrawSphere({ x2Fin, 1.0f, 0.0f }, 0.15f, RED);

                DrawSphere({ posX2, 1.0f, 0.0f }, 0.7f, LIME);
                DrawSphereWires({ posX2, 1.0f, 0.0f }, 0.71f, 12, 12, DARKGREEN);
            }

            // --- 3. CILINDRO: Movimiento Oscilatorio (M.A.S.) ---
            if (escena == 3 || escena == 5)
            {
                DrawLine3D({ centroOsc - amplitud, 1.0f, 0.0f }, { centroOsc + amplitud, 1.0f, 0.0f }, PURPLE);
                DrawCylinder({ posX3, 0.3f, 0.0f }, 0.6f, 0.6f, 1.4f, 12, PURPLE);
                DrawCylinderWires({ posX3, 0.3f, 0.0f }, 0.61f, 0.61f, 1.41f, 12, DARKPURPLE);
            }

            // --- 4. CUBO + PIVOTE: Movimiento Orbital (M.C.U.) ---
            if (escena == 4 || escena == 5)
            {
                // Pivote central y guía de órbita circular en el plano XZ
                DrawSphereWires({ centroOrbX, 1.0f, 0.0f }, 0.4f, 8, 8, GRAY);
                DrawCircle3D({ centroOrbX, 1.0f, 0.0f }, radioOrb, { 1.0f, 0.0f, 0.0f }, 90.0f, ORANGE);
                DrawLine3D({ centroOrbX, 1.0f, 0.0f }, { posX4, 1.0f, posZ4 }, MAROON); // Vector radio

                DrawCube({ posX4, 1.0f, posZ4 }, 1.0f, 1.0f, 1.0f, ORANGE);
                DrawCubeWires({ posX4, 1.0f, posZ4 }, 1.01f, 1.01f, 1.01f, MAROON);
            }

        EndMode3D();

        // --------------------------------------------------------------------
        // 5. PANEL DIDÁCTICO Y TELEMETRÍA EN VIVO
        // --------------------------------------------------------------------
        DrawRectangle(10, 10, 640, 165, Fade(RAYWHITE, 0.88f));
        DrawRectangleLines(10, 10, 640, 165, DARKGRAY);

        DrawText("TUTORIAL 2: CINEMATICA 3D (FMODF, EASING, OSCILATORIO Y ORBITAL)", 20, 18, 16, BLACK);
        DrawText("Escenas: [1] Lineal  [2] Easing  [3] Oscilatorio  [4] Orbital  [5] Todas", 20, 40, 15, DARKGRAY);
        DrawText("Camara: Flechas (Orbitar/Zoom) | W/S (Altura)", 20, 60, 15, DARKGRAY);

        DrawText(TextFormat("[1] Lineal (Cubo Azul)     -> u = %.2f | x = %.2f", uLineal, posX1), 20, 86, 15, DARKBLUE);
        DrawText(TextFormat("[2] Easing (Esfera Verde)  -> ease = %.2f | x = %.2f", ease, posX2), 20, 106, 15, DARKGREEN);
        DrawText(TextFormat("[3] Oscilatorio (Cilindro) -> sin(wt) = %.2f | x = %.2f", sinf(t * 2.5f), posX3), 20, 126, 15, DARKPURPLE);
        DrawText(TextFormat("[4] Orbital (Cubo Naranja) -> theta = %.2f rad | (%.1f, %.1f)", fmodf(anguloOrb, 6.283f), posX4, posZ4), 20, 146, 15, MAROON);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
