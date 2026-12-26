\
#include <3ds.h>
#include <stdio.h>
#include <string.h>

static int selected = 0;
static const char* items[] = {
    "Series information",
    "Season 1",
    "Season 2",
    "Season 3",
    "Official viewing options",
    "About this app"
};
static const int itemCount = sizeof(items) / sizeof(items[0]);

static void drawPage(PrintConsole* top, PrintConsole* bottom) {
    consoleSelect(top);
    consoleClear();
    printf("\x1b[1;1H");
    printf("========================================\n");
    printf("             3DS STREAM                 \n");
    printf("          SKYLANDERS EDITION             \n");
    printf("========================================\n\n");
    printf("       SKYLANDERS ACADEMY\n\n");
    printf("  Spyro  |  Stealth Elf  |  Eruptor\n\n");
    printf("  A fan-made catalog interface.\n");
    printf("  Episodes are not included.\n\n");
    printf("  Use DOWN/UP and A to select.\n");

    consoleSelect(bottom);
    consoleClear();
    printf("\x1b[1;1H");
    printf("--------------- LIBRARY ----------------\n\n");
    for (int i = 0; i < itemCount; i++) {
        printf("%s %s\n", i == selected ? ">" : " ", items[i]);
    }
    printf("\n----------------------------------------\n");
    printf("A: Open     B: Back     START: Exit\n");
    printf("\n");
    printf("This prototype does not stream video.\n");
}

static void showDetails(int index, PrintConsole* top, PrintConsole* bottom) {
    consoleSelect(top);
    consoleClear();
    printf("3DS STREAM\n\n");
    printf("SKYLANDERS ACADEMY\n\n");
    consoleSelect(bottom);
    consoleClear();
    switch (index) {
        case 0:
            printf("SERIES INFORMATION\n\n");
            printf("Animated adventure series set in\n");
            printf("the Skylanders universe.\n\n");
            printf("This app is an unofficial fan-made\n");
            printf("catalog, not affiliated with Activision.\n");
            break;
        case 1:
        case 2:
        case 3:
            printf("%s\n\n", items[index]);
            printf("Episode listings are not bundled.\n");
            printf("No copyrighted episodes are hosted\n");
            printf("or unlocked by this app.\n");
            break;
        case 4:
            printf("OFFICIAL VIEWING OPTIONS\n\n");
            printf("Check legal streaming services in\n");
            printf("your region for availability.\n\n");
            printf("This prototype has no web video player.\n");
            break;
        default:
            printf("ABOUT\n\n");
            printf("3DS Stream - Skylanders Edition\n");
            printf("Version 0.1 (catalog prototype)\n\n");
            printf("Open-source starter project.\n");
            break;
    }
    printf("\n\nB: Return     START: Exit");
}

int main(int argc, char* argv[]) {
    gfxInitDefault();
    consoleInit(GFX_TOP, NULL);
    PrintConsole bottom;
    consoleInit(GFX_BOTTOM, &bottom);

    PrintConsole* top = consoleGetDefault();
    bool inDetails = false;
    bool running = true;
    drawPage(top, &bottom);

    while (aptMainLoop() && running) {
        hidScanInput();
        u32 kDown = hidKeysDown();

        if (kDown & KEY_START) {
            running = false;
        } else if (inDetails && (kDown & KEY_B)) {
            inDetails = false;
            drawPage(top, &bottom);
        } else if (!inDetails && (kDown & KEY_DOWN)) {
            selected = (selected + 1) % itemCount;
            drawPage(top, &bottom);
        } else if (!inDetails && (kDown & KEY_UP)) {
            selected = (selected + itemCount - 1) % itemCount;
            drawPage(top, &bottom);
        } else if (!inDetails && (kDown & KEY_A)) {
            inDetails = true;
            showDetails(selected, top, &bottom);
        }

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
    }

    gfxExit();
    return 0;
}
