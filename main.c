#include <3ds.h>
#include <stdio.h>
#include <math.h>

/* First playable input prototype. This is a 2D placeholder while the 3D
   citro3D renderer is being built; it is not the final game. */
#define SCREEN_W 50
#define SCREEN_H 28
#define PLAYER_MIN_X 1.0f
#define PLAYER_MAX_X 48.0f
#define PLAYER_MIN_Y 2.0f
#define PLAYER_MAX_Y 25.0f

int main(int argc, char **argv)
{
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);

    float playerX = 25.0f;
    float playerY = 14.0f;
    float speed = 0.18f;
    int frame = 0;

    while (aptMainLoop()) {
        hidScanInput();
        u32 down = hidKeysDown();
        u32 held = hidKeysHeld();
        circlePosition pad;
        hidCircleRead(&pad);

        if (down & KEY_START) break;

        /* Circle Pad movement, with D-pad fallback. */
        float dx = (float)pad.dx / 156.0f;
        float dy = (float)pad.dy / 156.0f;
        if (held & KEY_LEFT)  dx = -1.0f;
        if (held & KEY_RIGHT) dx =  1.0f;
        if (held & KEY_UP)    dy = -1.0f;
        if (held & KEY_DOWN)  dy =  1.0f;

        playerX += dx * speed;
        playerY += dy * speed;
        if (playerX < PLAYER_MIN_X) playerX = PLAYER_MIN_X;
        if (playerX > PLAYER_MAX_X) playerX = PLAYER_MAX_X;
        if (playerY < PLAYER_MIN_Y) playerY = PLAYER_MIN_Y;
        if (playerY > PLAYER_MAX_Y) playerY = PLAYER_MAX_Y;

        /* Simple 30 Hz update target: wait for two 60 Hz VBlanks. */
        gspWaitForVBlank();
        gspWaitForVBlank();
        frame++;

        printf("\x1b[2J\x1b[H");
        printf("ODYSSEY 3DS - INPUT PROTOTYPE\n");
        printf("New Nintendo 3DS | target: 30 FPS\n\n");
        printf("Use the Circle Pad or D-pad to move.\n");
        printf("Press START to exit.\n\n");
        printf("+------------------------------------------------+\n");
        for (int y = 0; y < SCREEN_H; y++) {
            printf("|");
            for (int x = 0; x < SCREEN_W; x++) {
                int px = (int)(playerX + 0.5f);
                int py = (int)(playerY + 0.5f);
                if (x == px && y == py) printf("M");
                else if (y == SCREEN_H - 1) printf("-");
                else printf(" ");
            }
            printf("|\n");
        }
        printf("+------------------------------------------------+\n");
        printf("Prototype frame: %d\n", frame);

        gfxFlushBuffers();
        gfxSwapBuffers();
    }

    gfxExit();
    return 0;
}
