/**
 * ============================================================================
 * TUTORIAL 1: TRANSFORMACIONES GEOMÉTRICAS EN 3D CON RAYLIB Y RLGL
 * ============================================================================
 * Temas cubiertos:
 *   1. Traslación (Desplazamiento vectorial: P' = P + T)
 *   2. Rotación   (Giro angular sobre ejes X, Y, Z mediante matrices rlgl)
 *   3. Escalamiento (Homotecia uniforme y oscilante: P' = S * P)
 *   4. Vista General (Todas las transformaciones simultáneas con distintas figuras)
 *
 * Controles:
 *   - Teclas [1], [2], [3], [4] : Cambiar de escena/transformación
 *   - Flechas IZQ / DER         : Orbitar cámara horizontalmente
 *   - Flechas ARR / ABA         : Acercar / Alejar cámara (Radio)
 *   - Teclas W / S              : Subir / Bajar altura de cámara
 * ============================================================================
 */

#include "raylib.h"
#include "rlgl.h"
#include <math.h>

int main(void)
{
    const int screenWidth = 1024;
    const int screenHeight = 720;

    InitWindow(screenWidth, screenHeight, "Tutorial 1: Transformaciones 3D (Traslacion, Rotacion, Escalamiento)");
    SetTargetFPS(60);

    // Configuración inicial de la cámara en perspectiva 3D
    Camera3D cam = { 0 };
    cam.position = { 0.0f, 8.0f, 16.0f };
    cam.target   = { 0.0f, 0.5f, 0.0f };
    cam.up       = { 0.0f, 1.0f, 0.0f };
    cam.fovy     = 45.0f;
    cam.projection = CAMERA_PERSPECTIVE;

    // Parámetros de control orbital para explorar la escena libremente
    float camRadio  = 16.0f;
    float camAngulo = 1.5708f; // ~PI/2 radianes (vista frontal inicial)
    float camAltura = 8.0f;

    // Control de escenas didácticas (4 = Vista completa por defecto)
    int modo = 4;
    float t = 0.0f;

    while (!WindowShouldClose())
    {
        float dt = GetFrameTime();
        t += dt;

        // --------------------------------------------------------------------
        // 1. CONTROLES DE NAVEGACIÓN DE CÁMARA ORBITAL
        // --------------------------------------------------------------------
        if (IsKeyDown(KEY_LEFT))  camAngulo -= 1.5f * dt;
        if (IsKeyDown(KEY_RIGHT)) camAngulo += 1.5f * dt;
        if (IsKeyDown(KEY_UP))    camRadio = fmaxf(5.0f, camRadio - 10.0f * dt);
        if (IsKeyDown(KEY_DOWN))  camRadio = fminf(35.0f, camRadio + 10.0f * dt);
        if (IsKeyDown(KEY_W))     camAltura += 7.0f * dt;
        if (IsKeyDown(KEY_S))     camAltura = fmaxf(1.0f, camAltura - 7.0f * dt);

        // Conversión de coordenadas cilíndricas a cartesianas para la cámara
        cam.position.x = cosf(camAngulo) * camRadio;
        cam.position.z = sinf(camAngulo) * camRadio;
        cam.position.y = camAltura;

        // --------------------------------------------------------------------
        // 2. SELECTOR DE ESCENAS DIDÁCTICAS
        // --------------------------------------------------------------------
        if (IsKeyPressed(KEY_ONE))   modo = 1; // Solo Traslación
        if (IsKeyPressed(KEY_TWO))   modo = 2; // Solo Rotación
        if (IsKeyPressed(KEY_THREE)) modo = 3; // Solo Escalamiento
        if (IsKeyPressed(KEY_FOUR))  modo = 4; // Vista completa comparativa

        // --------------------------------------------------------------------
        // 3. CÁLCULOS MATEMÁTICOS DE LAS TRANSFORMACIONES
        // --------------------------------------------------------------------
        // A) Traslación: P' = P0 + T(t) -> Oscila entre 0 y +6 unidades en X
        Vector3 posOrigen = { -3.0f, 1.0f, 0.0f };
        float tx = 3.0f + sinf(t * 2.0f) * 3.0f;
        Vector3 posTrasladada = { posOrigen.x + tx, posOrigen.y, posOrigen.z };

        // B) Rotación: Ángulo oscilante entre -45° y +45°
        float anguloRot = sinf(t * 2.0f) * 45.0f;

        // C) Escalamiento: Factor oscilante entre 0.5x y 2.5x
        float factorEscala = 1.5f + sinf(t * 2.0f) * 1.0f;

        // --------------------------------------------------------------------
        // 4. RENDERIZADO DE LA ESCENA 3D
        // --------------------------------------------------------------------
        BeginDrawing();
        ClearBackground(RAYWHITE);

        BeginMode3D(cam);
            DrawGrid(24, 1.0f);

            // ================================================================
            // ESCENA 1: TRASLACIÓN 3D (Cubo fantasma + Cubo trasladado)
            // ================================================================
            if (modo == 1 || modo == 4)
            {
                float offsetZ = (modo == 4) ? -5.0f : 0.0f;

                // Referencia estática en posición original P0 (malla gris)
                DrawCube({ posOrigen.x, 1.0f, offsetZ }, 1.6f, 1.6f, 1.6f, Fade(LIGHTGRAY, 0.5f));
                DrawCubeWires({ posOrigen.x, 1.0f, offsetZ }, 1.6f, 1.6f, 1.6f, DARKGRAY);

                // Vector trayectoria entre P0 y P'
                DrawLine3D({ posOrigen.x, 1.0f, offsetZ }, { posTrasladada.x, 1.0f, offsetZ }, RED);

                // Objeto trasladado mediante suma vectorial directa
                DrawCube({ posTrasladada.x, 1.0f, offsetZ }, 1.6f, 1.6f, 1.6f, RED);
                DrawCubeWires({ posTrasladada.x, 1.0f, offsetZ }, 1.6f, 1.6f, 1.6f, MAROON);
            }

            // ================================================================
            // ESCENA 2: ROTACIÓN 3D EN EJES X, Y, Z (Usando Cilindros/Conos)
            // ================================================================
            if (modo == 2 || modo == 4)
            {
                float offsetZ = (modo == 4) ? 0.0f : 0.0f;

                // Rotación sobre Eje X (Rojo)
                rlPushMatrix();
                    rlTranslatef(-4.0f, 1.2f, offsetZ);
                    rlRotatef(anguloRot, 1.0f, 0.0f, 0.0f);
                    DrawCylinder({ 0.0f, -0.8f, 0.0f }, 0.7f, 0.7f, 1.6f, 12, PINK);
                    DrawCylinderWires({ 0.0f, -0.8f, 0.0f }, 0.71f, 0.71f, 1.61f, 12, MAROON);
                rlPopMatrix();

                // Rotación sobre Eje Y (Verde) - Prisma hexagonal para notar el giro
                rlPushMatrix();
                    rlTranslatef(0.0f, 1.2f, offsetZ);
                    rlRotatef(anguloRot, 0.0f, 1.0f, 0.0f);
                    DrawCylinder({ 0.0f, -0.8f, 0.0f }, 0.8f, 0.8f, 1.6f, 6, GREEN);
                    DrawCylinderWires({ 0.0f, -0.8f, 0.0f }, 0.81f, 0.81f, 1.61f, 6, DARKGREEN);
                rlPopMatrix();

                // Rotación sobre Eje Z (Azul) - Cono (radio superior = 0)
                rlPushMatrix();
                    rlTranslatef(4.0f, 1.2f, offsetZ);
                    rlRotatef(anguloRot, 0.0f, 0.0f, 1.0f);
                    DrawCylinder({ 0.0f, -0.8f, 0.0f }, 0.0f, 0.8f, 1.6f, 12, SKYBLUE);
                    DrawCylinderWires({ 0.0f, -0.8f, 0.0f }, 0.0f, 0.81f, 1.61f, 12, DARKBLUE);
                rlPopMatrix();
            }

            // ================================================================
            // ESCENA 3: ESCALAMIENTO 3D (Esfera referencia + Esfera escalada)
            // ================================================================
            if (modo == 3 || modo == 4)
            {
                float offsetZ = (modo == 4) ? 5.0f : 0.0f;

                // Objeto original sin escalar (S = 1.0)
                DrawSphere({ -3.0f, 1.2f, offsetZ }, 0.8f, LIGHTGRAY);
                DrawSphereWires({ -3.0f, 1.2f, offsetZ }, 0.81f, 10, 10, DARKGRAY);

                // Objeto con escalamiento dinámico mediante matriz rlScalef
                rlPushMatrix();
                    rlTranslatef(3.0f, 1.2f, offsetZ);
                    rlScalef(factorEscala, factorEscala, factorEscala);
                    DrawSphere({ 0.0f, 0.0f, 0.0f }, 0.8f, ORANGE);
                    DrawSphereWires({ 0.0f, 0.0f, 0.0f }, 0.81f, 10, 10, BROWN);
                rlPopMatrix();
            }

        EndMode3D();

        // --------------------------------------------------------------------
        // 5. INTERFAZ DIDÁCTICA Y TELEMETRÍA EN TIEMPO REAL
        // --------------------------------------------------------------------
        DrawRectangle(10, 10, 560, 145, Fade(SKYBLUE, 0.25f));
        DrawRectangleLines(10, 10, 560, 145, DARKBLUE);

        DrawText("TUTORIAL 1: TRANSFORMACIONES GEOMETRICAS 3D", 20, 18, 18, DARKBLUE);
        DrawText("Modos: [1] Traslacion  [2] Rotacion  [3] Escalamiento  [4] Todas", 20, 44, 15, BLACK);
        DrawText("Camara: Flechas (Orbitar/Zoom) | W/S (Altura)", 20, 64, 15, DARKGRAY);

        // Valores matemáticos en vivo
        DrawText(TextFormat("Traslacion Tx = %.2f u  -> PosX = %.2f", tx, posTrasladada.x), 20, 90, 15, MAROON);
        DrawText(TextFormat("Rotacion Angulo = %.1f deg (Ejes X, Y, Z)", anguloRot), 20, 110, 15, DARKGREEN);
        DrawText(TextFormat("Escalamiento Factor S = %.2fx", factorEscala), 20, 130, 15, BROWN);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
