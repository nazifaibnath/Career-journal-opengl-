#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstring>
#include <cstdio>
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")

void playLoopSound(const char* filename){
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    int i = strlen(path) - 1;
    while(i >= 0 && path[i] != '\\' && path[i] != '/') i--;
    path[i+1] = '\0';
    strcat(path, filename);
    PlaySoundA(NULL, NULL, 0);
    PlaySoundA(path, NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
}

void playOnceSound(const char* filename){
    char path[MAX_PATH];
    GetModuleFileNameA(NULL, path, MAX_PATH);
    int i = strlen(path) - 1;
    while(i >= 0 && path[i] != '\\' && path[i] != '/') i--;
    path[i+1] = '\0';
    strcat(path, filename);
    PlaySoundA(path, NULL, SND_FILENAME | SND_ASYNC);
}

void stopSound(){
    PlaySoundA(NULL, NULL, 0);
}

#define PI 3.14159265358979323846



enum Scene {
    SCENE_COVER = 0,
     SCENE_INSTRUCTION,
    SCENE_SCHOOL,
    SCENE_COLLEGE,
    SCENE_UNIVERSITY,
    SCENE_CONVOCATION,
    SCENE_CAREER,
    SCENE_COUNT
};

static Scene currentScene = SCENE_COVER;

void drawText(float x, float y, const char* text, void* font) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c; c++)
        glutBitmapCharacter(font, *c);
}

void drawRect(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void drawRectOutline(float x1, float y1, float x2, float y2) {
    glBegin(GL_LINE_LOOP);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void drawCircle(float cx, float cy, float r, int seg = 80) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= seg; i++) {
        float a = 2 * PI * i / seg;
        glVertex2f(cx + r * cos(a), cy + r * sin(a));
    }
    glEnd();
}

// COVER PAGE

void drawKey(float cx, float cy, float w, float h, const char* label, void* font) {
    float hw = w * 0.5f, hh = h * 0.5f;
    glColor3f(0.5f, 0.5f, 0.5f);
    drawRect(cx - hw + 0.006f, cy - hh - 0.006f, cx + hw + 0.006f, cy + hh - 0.006f);
    glColor3f(0.88f, 0.88f, 0.92f);
    drawRect(cx - hw, cy - hh, cx + hw, cy + hh);
    glColor3f(0.98f, 0.98f, 1.0f);
    drawRect(cx - hw, cy + hh - 0.012f, cx + hw, cy + hh);
    glColor3f(0.3f, 0.3f, 0.4f);
    glLineWidth(1.5f);
    drawRectOutline(cx - hw, cy - hh, cx + hw, cy + hh);
    glColor3f(0.1f, 0.1f, 0.1f);
    drawText(cx - hw * 0.55f, cy - hh * 0.35f, label, font);
}

void drawArrowUp(float cx, float cy, float size, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
        glVertex2f(cx, cy + size);
        glVertex2f(cx - size, cy);
        glVertex2f(cx + size, cy);
    glEnd();
    drawRect(cx - size * 0.4f, cy - size, cx + size * 0.4f, cy);
}

void drawArrowDown(float cx, float cy, float size, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
        glVertex2f(cx, cy - size);
        glVertex2f(cx - size, cy);
        glVertex2f(cx + size, cy);
    glEnd();
    drawRect(cx - size * 0.4f, cy, cx + size * 0.4f, cy + size);
}

// INSTRUCTION PAGE
void drawInstructionPage() {
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(0.10f, 0.12f, 0.18f);
    drawRect(-1.0f, -1.0f, 1.0f, 1.0f);


    glColor3f(0.80f, 0.80f, 0.80f);
    glLineWidth(2.0f);
    drawRectOutline(-0.95f, -0.95f, 0.95f, 0.95f);


    glColor3f(0.30f, 0.40f, 0.60f);
    drawRect(-0.35f, 0.75f, 0.35f, 0.85f);


    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(-0.22f, 0.77f, "INSTRUCTIONS", GLUT_BITMAP_TIMES_ROMAN_24);


    glColor3f(0.70f, 0.70f, 0.70f);
    glLineWidth(1.5f);
    glBegin(GL_LINES);
        glVertex2f(-0.92f, 0.72f); glVertex2f(0.92f, 0.72f);
    glEnd();


    glColor3f(0.80f, 0.80f, 0.80f);
    drawText(-0.90f, 0.65f, "GLOBAL CONTROLS:", GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.70f, 0.70f, 0.70f);
    drawText(-0.88f, 0.60f, "• N = Next Scene", GLUT_BITMAP_HELVETICA_12);
    drawText(-0.88f, 0.55f, "• B = Previous Scene / Back to Cover", GLUT_BITMAP_HELVETICA_12);
    drawText(-0.88f, 0.50f, "• 1-7 = Jump to Specific Scene", GLUT_BITMAP_HELVETICA_12);
    drawText(-0.88f, 0.45f, "• ESC = Exit Program", GLUT_BITMAP_HELVETICA_12);

    glColor3f(0.70f, 0.70f, 0.70f);
    glBegin(GL_LINES);
        glVertex2f(-0.92f, 0.42f); glVertex2f(0.92f, 0.42f);
    glEnd();

    glColor3f(0.80f, 0.80f, 0.80f);
    drawText(-0.90f, 0.38f, "SCENE CONTROLS:", GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.70f, 0.70f, 0.70f);

    // Scene 1
    drawText(-0.88f, 0.33f, "Scene 1 (School):", GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.60f, 0.60f, 0.60f);
    drawText(-0.85f, 0.29f, "  UP / RIGHT Arrow = Start Animation", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, 0.26f, "  DOWN / LEFT Arrow = Pause Animation", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, 0.23f, "  Left/Right Mouse Click = Additional Controls", GLUT_BITMAP_HELVETICA_10);

    glColor3f(0.70f, 0.70f, 0.70f);
    // Scene 2
    drawText(-0.88f, 0.19f, "Scene 2 (College):", GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.60f, 0.60f, 0.60f);
    drawText(-0.85f, 0.15f, "  UP Arrow = Start Animation", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, 0.12f, "  DOWN Arrow = Pause Animation", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, 0.09f, "  Left/Right Mouse Click = Interactive Elements", GLUT_BITMAP_HELVETICA_10);

    glColor3f(0.70f, 0.70f, 0.70f);
    // Scene 3
    drawText(-0.88f, 0.05f, "Scene 3 (University):", GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.60f, 0.60f, 0.60f);
    drawText(-0.85f, 0.01f, "  O Key = Window ON", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, -0.02f, "  S Key = Window OFF", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, -0.05f, "  Left/Right Mouse = Lamp Control", GLUT_BITMAP_HELVETICA_10);

    glColor3f(0.70f, 0.70f, 0.70f);
    // Scene 4
    drawText(-0.88f, -0.09f, "Scene 4 (Convocation):", GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.60f, 0.60f, 0.60f);
    drawText(-0.85f, -0.13f, "  Arrow Keys = Move Cloud", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, -0.16f, "  Left/Right Mouse Click = Screen Control", GLUT_BITMAP_HELVETICA_10);

    glColor3f(0.70f, 0.70f, 0.70f);
    // Scene 5
    drawText(-0.88f, -0.20f, "Scene 5 (Career):", GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.60f, 0.60f, 0.60f);
    drawText(-0.85f, -0.24f, "  DOWN Arrow = Pause", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, -0.27f, "  Right Mouse Click = Resume", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.85f, -0.30f, "  R Key = Replay Animation", GLUT_BITMAP_HELVETICA_10);

    glColor3f(0.70f, 0.70f, 0.70f);

    // Divider line before back button
    glColor3f(0.70f, 0.70f, 0.70f);
    glBegin(GL_LINES);
        glVertex2f(-0.92f, -0.58f); glVertex2f(0.92f, -0.58f);
    glEnd();

    // Navigation buttons hint box
    glColor3f(0.25f, 0.25f, 0.35f);
    drawRect(-0.50f, -0.75f, 0.50f, -0.62f);
    glColor3f(0.80f, 0.80f, 0.80f);
    drawText(-0.45f, -0.72f, "QUICK NAVIGATION KEYS:", GLUT_BITMAP_HELVETICA_12);
    glColor3f(0.70f, 0.70f, 0.70f);
    drawText(-0.48f, -0.67f, "N = Next Scene", GLUT_BITMAP_HELVETICA_10);
    drawText(-0.48f, -0.64f, "B = Previous Scene", GLUT_BITMAP_HELVETICA_10);

    // Back button
    glColor3f(0.40f, 0.15f, 0.15f);
    drawRect(-0.35f, -0.92f, 0.35f, -0.82f);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(-0.28f, -0.895f, "PRESS 'B' TO GO BACK", GLUT_BITMAP_HELVETICA_18);

    // Bottom border decoration
    glColor3f(0.30f, 0.30f, 0.30f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.95f, -0.96f); glVertex2f(0.95f, -0.96f);
    glEnd();

    glutSwapBuffers();
}

void displayCover() {
    glClear(GL_COLOR_BUFFER_BIT);

    // White background
    glColor3f(1.0f, 1.0f, 1.0f);
    drawRect(-1, -1, 1, 1);

    // Outer borders
    glColor3f(0.0f, 0.0f, 0.0f);
    glLineWidth(3.0f);
    drawRectOutline(-0.95f, -0.95f, 0.95f, 0.95f);
    glLineWidth(1.5f);
    drawRectOutline(-0.92f, -0.92f, 0.92f, 0.92f);

    // University Name
    glColor3f(0.0f, 0.0f, 0.6f);
    drawText(-0.43f, 0.85f, "American International University-Bangladesh (AIUB)", GLUT_BITMAP_TIMES_ROMAN_24);

    // Department
    glColor3f(0.0f, 0.0f, 0.0f);
    drawText(-0.38f, 0.75f, "Department of Computer Science and Engineering (CSE)", GLUT_BITMAP_HELVETICA_18);

    // Subject
    drawText(-0.36f, 0.65f, "COURSE: Computer Graphics (Spring 2025-2026)", GLUT_BITMAP_HELVETICA_18);

    // Section & Group
    drawText(-0.23f, 0.57f, "Section: I                    Group: 2", GLUT_BITMAP_HELVETICA_18);

    // Submitted by (Centered)
    glColor3f(0.0f, 0.0f, 0.0f);
    drawText(-0.50f, 0.49f, "Course Teacher: Mahfujur Rahman", GLUT_BITMAP_HELVETICA_18);

    // Submitted date (Right side)
    drawText(0.14f, 0.49f, "Submitted date: 07-05-2026", GLUT_BITMAP_HELVETICA_18);

    // Separator line
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex2f(-0.92f, 0.43f); glVertex2f(0.92f, 0.43f);
    glEnd();

    // Project Title Label
    glColor3f(0.0f, 0.0f, 0.6f);
    drawText(-0.10f, 0.37f, "Project Title:", GLUT_BITMAP_HELVETICA_18);

    // Project Title
    glColor3f(0.7f, 0.0f, 0.0f);
    drawText(-0.42f, 0.29f, "Pathway to Success: Education-to-Career Journey Through Life", GLUT_BITMAP_HELVETICA_18);



    // Group Information
    glColor3f(0.0f, 0.0f, 0.6f);
    drawText(-0.85f, 0.14f, "Group Information:", GLUT_BITMAP_HELVETICA_18);

    // Table
    float tableTop = 0.10f;
    float rowHeight = 0.105f;


    glColor3f(0.0f, 0.0f, 0.0f);
    for (int i = 0; i <= 6; i++) {
        drawRectOutline(-0.90f, tableTop - i * rowHeight, .90f, tableTop - (i-1) * rowHeight);
    }

    glBegin(GL_LINES);
    glVertex2f(-0.60f, tableTop); glVertex2f(-0.60f, tableTop - 5.5f * rowHeight);
    glVertex2f(0.10f, tableTop); glVertex2f(0.10f, tableTop - 5.5f * rowHeight);
    glEnd();
    drawText(-0.80f, tableTop - 0.07f, "Sl. No.", GLUT_BITMAP_HELVETICA_18);
    drawText(-0.55f, tableTop - 0.07f, "Name", GLUT_BITMAP_HELVETICA_18);
    drawText(0.15f, tableTop - 0.07f, "ID", GLUT_BITMAP_HELVETICA_18);

    const char* names[] = {"Nazifa Ibnath", "Mohammad Shaad Mamun", "Raisa Labiba Karim", "Ruma Akter", "Mashfia Huda Mim"};
    const char* ids[] = {"22-49125-3", "22-49139-3", "23-50824-1", "23-52610-2", "23-54091-3"};
    int serials[] = {11, 12, 19, 34, 37};

    for (int i = 0; i < 5; i++) {
        char num[5];
        sprintf(num, "%d", serials[i]);
        drawText(-0.78f, tableTop - (i + 1) * rowHeight - 0.07f, num, GLUT_BITMAP_HELVETICA_18);
        drawText(-0.55f, tableTop - (i + 1) * rowHeight - 0.07f, names[i], GLUT_BITMAP_HELVETICA_18);
        drawText(0.18f, tableTop - (i + 1) * rowHeight - 0.07f, ids[i], GLUT_BITMAP_HELVETICA_18);
    }

    // Navigation Instruction
    glColor3f(0.0f, 0.5f, 0.0f);
    drawText(-0.25f, -0.88f, "PRESS 'N' FOR INSTRUCTIONS", GLUT_BITMAP_HELVETICA_18);

   glutSwapBuffers();
}
// SCENE 1: SCHOOL
static float school_girlX = 0.0f;
static float school_girlY = -1.20f;
static float school_girlSpeed = 0.004f;
static float school_walkCycle = 0.0f;
static bool school_girlStopped = false;
static bool school_girlMoving = false;
static float school_cloud1X = -0.70f;
static float school_cloud2X = 0.52f;
static float school_cloud3X = -0.20f;
static float school_cloudSpeed = 0.0008f;
static int school_winW = 900, school_winH = 600;

void school_drawRect(float x1, float y1, float x2, float y2) {
    drawRect(x1, y1, x2, y2);
}

void school_drawCircle(float cx, float cy, float r, int seg = 80) {
    drawCircle(cx, cy, r, seg);
}

void school_drawResponsiveText(float x_norm, float y_norm, const char* s, void* font) {
    school_winW = glutGet(GLUT_WINDOW_WIDTH);
    school_winH = glutGet(GLUT_WINDOW_HEIGHT);
    if (school_winW < 50) school_winW = 50;
    if (school_winH < 50) school_winH = 50;

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, school_winW, 0, school_winH);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    float x_pixel = (x_norm + 1.0f) * school_winW / 2.0f;
    float y_pixel = (y_norm + 1.0f) * school_winH / 2.0f;
    int textLen = strlen(s);
    float charWidth = 7.0f;
    if (font == GLUT_BITMAP_HELVETICA_18) charWidth = 9.0f;
    else if (font == GLUT_BITMAP_HELVETICA_12) charWidth = 7.0f;
    else charWidth = 6.0f;

    float textWidth = textLen * charWidth;
    float x_pos = x_pixel - (textWidth / 2.0f);

    glRasterPos2f(x_pos, y_pixel);
    for (const char* c = s; *c; c++) glutBitmapCharacter(font, *c);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

void school_drawSky() {
    glBegin(GL_QUADS);
    glColor3f(0.88f, 0.72f, 0.28f); glVertex2f(-1, 1); glVertex2f(1, 1);
    glColor3f(0.96f, 0.88f, 0.52f); glVertex2f(1, 0.0f); glVertex2f(-1, 0.0f);
    glEnd();
}

void school_drawSun() {
    glColor3f(1.0f, 0.96f, 0.72f);
    school_drawCircle(0.0f, 0.58f, 0.12f);
    glColor3f(1.0f, 0.98f, 0.82f);
    school_drawCircle(0.0f, 0.58f, 0.08f);
}

void school_drawCloud(float cx, float cy, float sc) {
    glColor3f(0.97f, 0.96f, 0.88f);
    school_drawCircle(cx, cy, 0.085f * sc);
    school_drawCircle(cx + 0.08f * sc, cy - 0.02f, 0.065f * sc);
    school_drawCircle(cx - 0.08f * sc, cy - 0.02f, 0.065f * sc);
    school_drawCircle(cx + 0.04f * sc, cy + 0.05f, 0.052f * sc);
    school_drawCircle(cx - 0.04f * sc, cy + 0.05f, 0.052f * sc);
    school_drawCircle(cx + 0.12f * sc, cy + 0.01f, 0.045f * sc);
    school_drawCircle(cx - 0.12f * sc, cy + 0.01f, 0.045f * sc);
}

void school_drawLushTree(float cx, float gy, float th, float tw, float cr) {
    glColor3f(0.22f, 0.14f, 0.06f);
    school_drawRect(cx - tw / 2 + 0.008f, gy, cx + tw / 2 + 0.008f, gy + th * 0.6f);
    glColor3f(0.30f, 0.20f, 0.09f);
    school_drawRect(cx - tw / 2, gy, cx + tw / 2, gy + th);
    glColor3f(0.10f, 0.28f, 0.10f);
    school_drawCircle(cx, gy + th + cr * 0.3f, cr * 1.0f);
    school_drawCircle(cx - cr * 0.5f, gy + th + cr * 0.2f, cr * 0.75f);
    school_drawCircle(cx + cr * 0.5f, gy + th + cr * 0.2f, cr * 0.75f);
    glColor3f(0.16f, 0.40f, 0.16f);
    school_drawCircle(cx, gy + th + cr * 0.6f, cr * 0.85f);
    school_drawCircle(cx - cr * 0.45f, gy + th + cr * 0.5f, cr * 0.65f);
    school_drawCircle(cx + cr * 0.45f, gy + th + cr * 0.5f, cr * 0.65f);
    glColor3f(0.22f, 0.52f, 0.20f);
    school_drawCircle(cx, gy + th + cr * 0.9f, cr * 0.65f);
    school_drawCircle(cx - cr * 0.3f, gy + th + cr * 0.75f, cr * 0.50f);
    school_drawCircle(cx + cr * 0.3f, gy + th + cr * 0.75f, cr * 0.50f);
    glColor3f(0.30f, 0.60f, 0.25f);
    school_drawCircle(cx, gy + th + cr * 1.1f, cr * 0.38f);
}

void school_drawGround() {
    glColor3f(0.72f, 0.57f, 0.36f);
    school_drawRect(-1, -1, 1, 0.0f);
    glColor3f(0.58f, 0.46f, 0.28f);
    school_drawRect(-1, -1, -0.68f, 0.0f);
    school_drawRect(0.68f, -1, 1, 0.0f);
    glColor3f(0.78f, 0.63f, 0.42f);
    school_drawRect(-0.30f, -1, 0.30f, 0.0f);
    glColor3f(0.82f, 0.68f, 0.46f);
    school_drawRect(-0.12f, -1, 0.12f, 0.0f);
    glColor3f(0.66f, 0.63f, 0.56f);
    school_drawRect(-0.68f, -0.12f, -0.30f, 0.00f);
    school_drawRect(0.30f, -0.12f, 0.68f, 0.00f);
    glColor3f(0.55f, 0.52f, 0.46f);
    for (float lx = -0.68f; lx < -0.30f; lx += 0.095f)
        school_drawRect(lx, -0.12f, lx + 0.003f, 0.00f);
    for (float lx = 0.30f; lx < 0.68f; lx += 0.095f)
        school_drawRect(lx, -0.12f, lx + 0.003f, 0.00f);
}

void school_drawWalls() {
    glColor3f(0.78f, 0.65f, 0.44f);
    school_drawRect(-1.0f, -0.08f, -0.68f, 0.42f);
    glColor3f(0.72f, 0.60f, 0.40f);
    for (float wy = 0.05f; wy < 0.42f; wy += 0.08f)
        school_drawRect(-1.0f, wy, -0.68f, wy + 0.003f);
    glColor3f(0.60f, 0.50f, 0.34f);
    school_drawRect(-1.0f, 0.40f, -0.68f, 0.47f);
    glColor3f(0.65f, 0.54f, 0.36f);
    school_drawRect(-1.0f, -0.10f, -0.68f, -0.04f);

    glColor3f(0.78f, 0.65f, 0.44f);
    school_drawRect(0.68f, -0.08f, 1.0f, 0.42f);
    glColor3f(0.72f, 0.60f, 0.40f);
    for (float wy = 0.05f; wy < 0.42f; wy += 0.08f)
        school_drawRect(0.68f, wy, 1.0f, wy + 0.003f);
    glColor3f(0.60f, 0.50f, 0.34f);
    school_drawRect(0.68f, 0.40f, 1.0f, 0.47f);
    glColor3f(0.65f, 0.54f, 0.36f);
    school_drawRect(0.68f, -0.10f, 1.0f, -0.04f);
}

void school_drawPillar(float cx, float bot, float top, float hw) {
    glColor3f(0.56f, 0.46f, 0.30f);
    school_drawRect(cx + hw - 0.012f, bot, cx + hw + 0.008f, top);
    glColor3f(0.78f, 0.65f, 0.44f);
    school_drawRect(cx - hw, bot, cx + hw, top);
    glColor3f(0.58f, 0.48f, 0.32f);
    school_drawRect(cx - hw, bot + 0.02f, cx - hw + 0.020f, top - 0.02f);
    glColor3f(0.58f, 0.48f, 0.32f);
    school_drawRect(cx - hw * 1.14f, bot, cx + hw * 1.14f, bot + 0.035f);
    school_drawRect(cx - hw * 1.16f, top - 0.02f, cx + hw * 1.16f, top + 0.045f);
    glColor3f(0.65f, 0.55f, 0.38f);
    school_drawRect(cx - hw * 1.10f, top + 0.03f, cx + hw * 1.10f, top + 0.070f);
    glColor3f(0.70f, 0.60f, 0.42f);
    school_drawRect(cx - hw * 1.05f, top + 0.060f, cx + hw * 1.05f, top + 0.085f);
}

void school_drawGateBeam() {
    float beamBot = 0.56f, beamTop = 0.66f;
    glColor3f(0.30f, 0.26f, 0.20f);
    school_drawRect(-0.76f, beamBot - 0.008f, 0.76f + 0.008f, beamTop - 0.008f);
    glColor3f(0.38f, 0.36f, 0.32f);
    school_drawRect(-0.76f, beamBot, 0.76f, beamTop);
    glColor3f(0.48f, 0.46f, 0.40f);
    school_drawRect(-0.74f, beamBot + 0.008f, 0.74f, beamTop - 0.008f);
    glColor3f(0.55f, 0.53f, 0.47f);
    school_drawRect(-0.74f, beamTop - 0.014f, 0.74f, beamTop - 0.006f);
    glColor3f(0.26f, 0.24f, 0.20f);
    school_drawRect(-0.74f, beamBot + 0.004f, 0.74f, beamBot + 0.012f);
    glColor3f(0.32f, 0.30f, 0.26f);
    for (float lx = -0.65f; lx <= 0.65f; lx += 0.18f)
        school_drawRect(lx - 0.004f, beamBot + 0.010f, lx + 0.004f, beamTop - 0.010f);
}

void school_drawSignboard() {
    float sx1 = -0.65f, sx2 = 0.65f, sy1 = 0.645f, sy2 = 0.845f;
    glColor3f(0.30f, 0.28f, 0.22f);
    school_drawRect(sx1 + 0.006f, sy1 - 0.006f, sx2 + 0.006f, sy2 - 0.006f);
    glColor3f(0.96f, 0.95f, 0.90f);
    school_drawRect(sx1, sy1, sx2, sy2);
    glColor3f(0.28f, 0.24f, 0.16f);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(sx1, sy1); glVertex2f(sx2, sy1);
    glVertex2f(sx2, sy2); glVertex2f(sx1, sy2);
    glEnd();
    glColor3f(0.04f, 0.04f, 0.04f);
    school_drawResponsiveText(0.0f, 0.725f, "GOVT. PRIMARY SCHOOL, DHAKA", GLUT_BITMAP_HELVETICA_18);
}

void school_drawGrillPanel(float x1, float y1, float x2, float y2, int cols, int rows) {
    float w = x2 - x1, h = y2 - y1;
    float cs = w / cols, rs = h / rows;
    float bv = 0.008f, bh = 0.006f;
    glColor3f(0.08f, 0.09f, 0.10f);
    school_drawRect(x1, y1, x2, y2);
    glColor3f(0.24f, 0.26f, 0.28f);
    for (int c = 0; c <= cols; c++) {
        float bx = x1 + c * cs;
        school_drawRect(bx - bv, y1, bx + bv, y2);
        glColor3f(0.34f, 0.36f, 0.38f);
        school_drawRect(bx - bv, y1, bx - bv + 0.003f, y2);
        glColor3f(0.24f, 0.26f, 0.28f);
    }
    glColor3f(0.20f, 0.22f, 0.24f);
    for (int r = 0; r <= rows; r++) {
        float by = y1 + r * rs;
        school_drawRect(x1, by - bh, x2, by + bh);
    }
    glColor3f(0.32f, 0.34f, 0.36f);
    float ft = 0.020f;
    school_drawRect(x1, y1, x1 + ft, y2);
    school_drawRect(x2 - ft, y1, x2, y2);
    school_drawRect(x1, y1, x2, y1 + ft);
    school_drawRect(x1, y2 - ft, x2, y2);
}

void school_drawGatePanels() {
    school_drawGrillPanel(-0.70f, -0.48f, -0.38f, 0.56f, 3, 9);
    school_drawGrillPanel(0.38f, -0.48f, 0.70f, 0.56f, 3, 9);
}

void school_drawBuilding() {
    glColor3f(0.56f, 0.46f, 0.30f);
    school_drawRect(-0.70f, -0.04f, -0.34f, 0.36f);
    school_drawRect(0.34f, -0.04f, 0.70f, 0.36f);
    glColor3f(0.68f, 0.56f, 0.38f);
    school_drawRect(-0.70f, -0.02f, -0.36f, 0.35f);
    school_drawRect(0.36f, -0.02f, 0.70f, 0.35f);
    glColor3f(0.52f, 0.42f, 0.28f);
    school_drawRect(-0.70f, 0.33f, -0.36f, 0.38f);
    school_drawRect(0.36f, 0.33f, 0.70f, 0.38f);
    glColor3f(0.24f, 0.34f, 0.46f);
    school_drawRect(-0.64f, 0.10f, -0.54f, 0.24f);
    school_drawRect(-0.50f, 0.10f, -0.40f, 0.24f);
    school_drawRect(0.40f, 0.10f, 0.50f, 0.24f);
    school_drawRect(0.54f, 0.10f, 0.64f, 0.24f);
    glColor3f(0.56f, 0.46f, 0.30f);
    school_drawRect(-0.35f, -0.04f, 0.35f, 0.52f);
    glColor3f(0.72f, 0.60f, 0.40f);
    school_drawRect(-0.37f, -0.02f, 0.37f, 0.52f);
    glColor3f(0.52f, 0.43f, 0.28f);
    school_drawRect(-0.37f, 0.48f, 0.37f, 0.54f);
    glColor3f(0.22f, 0.17f, 0.10f);
    school_drawRect(-0.24f, -0.02f, -0.15f, 0.18f);
    school_drawRect(-0.045f, -0.02f, 0.045f, 0.18f);
    school_drawRect(0.15f, -0.02f, 0.24f, 0.18f);
    glColor3f(0.24f, 0.34f, 0.48f);
    school_drawRect(-0.32f, 0.24f, -0.22f, 0.38f);
    school_drawRect(-0.09f, 0.24f, 0.00f, 0.38f);
    school_drawRect(0.08f, 0.24f, 0.18f, 0.38f);
    school_drawRect(0.22f, 0.24f, 0.32f, 0.38f);
}

void school_drawPot(float cx, float gy) {
    glColor3f(0.72f, 0.38f, 0.18f);
    glBegin(GL_QUADS);
    glVertex2f(cx - 0.046f, gy);
    glVertex2f(cx + 0.046f, gy);
    glVertex2f(cx + 0.035f, gy + 0.068f);
    glVertex2f(cx - 0.035f, gy + 0.068f);
    glEnd();
    glColor3f(0.58f, 0.30f, 0.14f);
    school_drawRect(cx - 0.040f, gy + 0.062f, cx + 0.040f, gy + 0.078f);
    glColor3f(0.12f, 0.30f, 0.12f);
    glBegin(GL_TRIANGLES);
    glVertex2f(cx, gy + 0.072f); glVertex2f(cx - 0.072f, gy + 0.160f); glVertex2f(cx - 0.020f, gy + 0.155f);
    glVertex2f(cx, gy + 0.072f); glVertex2f(cx + 0.072f, gy + 0.160f); glVertex2f(cx + 0.020f, gy + 0.155f);
    glVertex2f(cx, gy + 0.072f); glVertex2f(cx - 0.055f, gy + 0.195f); glVertex2f(cx + 0.005f, gy + 0.190f);
    glVertex2f(cx, gy + 0.072f); glVertex2f(cx + 0.055f, gy + 0.195f); glVertex2f(cx - 0.005f, gy + 0.190f);
    glEnd();
    glColor3f(0.22f, 0.55f, 0.20f);
    glBegin(GL_TRIANGLES);
    glVertex2f(cx - 0.005f, gy + 0.075f); glVertex2f(cx - 0.050f, gy + 0.135f); glVertex2f(cx + 0.002f, gy + 0.130f);
    glVertex2f(cx + 0.005f, gy + 0.075f); glVertex2f(cx + 0.050f, gy + 0.135f); glVertex2f(cx - 0.002f, gy + 0.130f);
    glEnd();
}

void school_drawStudent(float cx, float gy, float wc, float sc) {
    float legSwing = sin(wc) * 0.022f * sc;
    float armSwing = sin(wc) * 0.018f * sc;
    float bodyBob = fabs(sin(wc)) * 0.006f * sc;
    float by = gy + bodyBob;

    glColor3f(0.50f, 0.38f, 0.20f);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, gy);
    for (int i = 0; i <= 30; i++) {
        float a = PI * i / 30.0f;
        glVertex2f(cx + 0.10f * sc * cos(a), gy - 0.018f * sc * sin(a));
    }
    glEnd();

    glColor3f(0.92f, 0.92f, 0.92f);
    school_drawRect(cx - 0.024f * sc + legSwing, by + 0.026f * sc,
                    cx - 0.008f * sc + legSwing, by + 0.115f * sc);
    glColor3f(0.06f, 0.06f, 0.08f);
    school_drawRect(cx - 0.026f * sc + legSwing, by,
                    cx - 0.006f * sc + legSwing, by + 0.026f * sc);

    glColor3f(0.92f, 0.92f, 0.92f);
    school_drawRect(cx + 0.008f * sc - legSwing, by + 0.026f * sc,
                    cx + 0.024f * sc - legSwing, by + 0.115f * sc);
    glColor3f(0.06f, 0.06f, 0.08f);
    school_drawRect(cx + 0.006f * sc - legSwing, by,
                    cx + 0.026f * sc - legSwing, by + 0.026f * sc);

    glColor3f(0.42f, 0.62f, 0.80f);
    glBegin(GL_QUADS);
    glVertex2f(cx - 0.058f * sc, by + 0.105f * sc);
    glVertex2f(cx + 0.058f * sc, by + 0.105f * sc);
    glVertex2f(cx + 0.046f * sc, by + 0.210f * sc);
    glVertex2f(cx - 0.046f * sc, by + 0.210f * sc);
    glEnd();
    glColor3f(0.36f, 0.55f, 0.72f);
    glBegin(GL_QUADS);
    glVertex2f(cx - 0.058f * sc, by + 0.105f * sc);
    glVertex2f(cx + 0.058f * sc, by + 0.105f * sc);
    glVertex2f(cx + 0.057f * sc, by + 0.118f * sc);
    glVertex2f(cx - 0.057f * sc, by + 0.118f * sc);
    glEnd();

    glColor3f(0.46f, 0.68f, 0.86f);
    school_drawRect(cx - 0.042f * sc, by + 0.210f * sc, cx + 0.042f * sc, by + 0.320f * sc);
    glColor3f(0.38f, 0.58f, 0.76f);
    school_drawRect(cx - 0.042f * sc, by + 0.210f * sc, cx - 0.030f * sc, by + 0.320f * sc);
    school_drawRect(cx + 0.030f * sc, by + 0.210f * sc, cx + 0.042f * sc, by + 0.320f * sc);

    glColor3f(0.62f, 0.44f, 0.30f);
    school_drawRect(cx - 0.065f * sc, by + 0.218f * sc + armSwing,
                    cx - 0.042f * sc, by + 0.295f * sc + armSwing);
    school_drawRect(cx + 0.042f * sc, by + 0.218f * sc - armSwing,
                    cx + 0.065f * sc, by + 0.295f * sc - armSwing);

    glColor3f(0.64f, 0.44f, 0.22f);
    school_drawRect(cx - 0.035f * sc, by + 0.188f * sc, cx + 0.035f * sc, by + 0.312f * sc);
    glColor3f(0.54f, 0.36f, 0.16f);
    school_drawRect(cx - 0.030f * sc, by + 0.200f * sc, cx + 0.030f * sc, by + 0.248f * sc);
    glColor3f(0.42f, 0.28f, 0.10f);
    school_drawRect(cx - 0.030f * sc, by + 0.258f * sc, cx + 0.030f * sc, by + 0.265f * sc);
    school_drawRect(cx - 0.030f * sc, by + 0.228f * sc, cx + 0.030f * sc, by + 0.235f * sc);
    glColor3f(0.50f, 0.33f, 0.14f);
    school_drawRect(cx - 0.026f * sc, by + 0.308f * sc, cx - 0.016f * sc, by + 0.320f * sc);
    school_drawRect(cx + 0.016f * sc, by + 0.308f * sc, cx + 0.026f * sc, by + 0.320f * sc);

    glColor3f(0.62f, 0.44f, 0.30f);
    school_drawRect(cx - 0.013f * sc, by + 0.318f * sc, cx + 0.013f * sc, by + 0.342f * sc);

    glColor3f(0.60f, 0.42f, 0.28f);
    school_drawCircle(cx, by + 0.382f * sc, 0.045f * sc);

    glColor3f(0.08f, 0.05f, 0.03f);
    school_drawCircle(cx, by + 0.390f * sc, 0.040f * sc);
    school_drawRect(cx - 0.044f * sc, by + 0.350f * sc, cx - 0.022f * sc, by + 0.390f * sc);
    school_drawRect(cx + 0.022f * sc, by + 0.350f * sc, cx + 0.044f * sc, by + 0.390f * sc);

    float ptSway = sin(wc * 0.5f) * 0.005f * sc;
    glColor3f(0.08f, 0.05f, 0.03f);
    school_drawRect(cx - 0.009f * sc + ptSway, by + 0.318f * sc,
                    cx + 0.009f * sc + ptSway, by + 0.365f * sc);
    glColor3f(0.20f, 0.10f, 0.05f);
    school_drawCircle(cx + ptSway, by + 0.318f * sc, 0.011f * sc);
}

void displaySchool() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    school_drawSky();
    school_drawSun();

    school_drawCloud(school_cloud1X, 0.86f, 1.0f);
    school_drawCloud(school_cloud2X, 0.90f, 0.85f);
    school_drawCloud(school_cloud3X, 0.80f, 0.55f);

    school_drawLushTree(-0.91f, 0.42f, 0.44f, 0.066f, 0.24f);
    school_drawLushTree(-0.79f, 0.42f, 0.32f, 0.052f, 0.18f);
    school_drawLushTree(0.77f, 0.42f, 0.34f, 0.054f, 0.19f);
    school_drawLushTree(0.89f, 0.42f, 0.44f, 0.066f, 0.24f);

    school_drawLushTree(-0.24f, 0.00f, 0.22f, 0.040f, 0.14f);
    school_drawLushTree(0.24f, 0.00f, 0.20f, 0.036f, 0.12f);

    school_drawBuilding();
    school_drawGround();
    school_drawWalls();
    school_drawGatePanels();

    school_drawPillar(-0.68f, -0.50f, 0.63f, 0.072f);
    school_drawPillar(0.68f, -0.50f, 0.63f, 0.072f);

    school_drawGateBeam();
    school_drawSignboard();

    school_drawPot(-0.87f, -0.45f);
    school_drawPot(0.87f, -0.45f);

    float t = (school_girlY - (-1.20f)) / ((-0.48f) - (-1.20f));
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    float girlScale = 1.0f - t * 0.55f;

    school_drawStudent(school_girlX, school_girlY, school_walkCycle, girlScale);

    glutSwapBuffers();
}
void updateSchool() {
    if (school_girlMoving && !school_girlStopped) {
        school_girlY += school_girlSpeed;
        school_walkCycle += 0.20f;
        if (school_girlY >= -0.48f) {
            school_girlY = -0.48f;
            school_girlStopped = true;
            school_girlMoving = false;
        }
    }

    school_cloud1X += school_cloudSpeed;
    school_cloud2X += school_cloudSpeed * 0.7f;
    school_cloud3X += school_cloudSpeed * 1.2f;
    if (school_cloud1X > 1.3f) school_cloud1X = -1.3f;
    if (school_cloud2X > 1.3f) school_cloud2X = -1.3f;
    if (school_cloud3X > 1.3f) school_cloud3X = -1.3f;
}
// SCENE 2: COLLEGE
static float college_girlX = 0.75f;
static float college_girlScale = 1.0f;
static float college_legAngle = 0.0f;
static int college_legDir = 1;
static float college_cloudOffset = 0.0f;
static bool college_animationRunning = false;
static bool college_soundPlaying = false;

void college_drawRectangle(float x1, float y1, float x2, float y2) {
    glBegin(GL_POLYGON);
        glVertex2f(x1, y1); glVertex2f(x2, y1);
        glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void college_drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_POLYGON);
        glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3);
    glEnd();
}

void college_fillRect(float x, float y, float w, float h) {
    college_drawRectangle(x, y, x + w, y + h);
}

void college_fillQuad(float x1, float y1, float x2, float y2,
              float x3, float y3, float x4, float y4) {
    glBegin(GL_POLYGON);
        glVertex2f(x1, y1); glVertex2f(x2, y2);
        glVertex2f(x3, y3); glVertex2f(x4, y4);
    glEnd();
}

void college_drawCirclePoly(float cx, float cy, float r, int n) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < n; i++) {
        float a = 2.0f * PI * i / n;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glEnd();
}

void college_drawEllipsePoly(float cx, float cy, float rx, float ry, int n) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < n; i++) {
        float a = 2.0f * PI * i / n;
        glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
    }
    glEnd();
}

void college_drawSemiPoly(float cx, float cy, float r, int n) {
    glBegin(GL_POLYGON);
    glVertex2f(cx - r, cy);
    for (int i = 0; i <= n; i++) {
        float a = PI * i / n;
        glVertex2f(cx + r * cosf(a), cy + r * sinf(a));
    }
    glVertex2f(cx + r, cy);
    glEnd();
}

void college_drawArch(float cx, float cy, float hw, float hh, int n) {
    college_fillRect(cx - hw, cy - hh, 2 * hw, hh);
    college_drawSemiPoly(cx, cy, hw, n);
}

void college_drawSky() {
    glBegin(GL_QUADS);
        glColor3f(0.14f, 0.62f, 0.80f);
        glVertex2f(-1.0f, 1.0f); glVertex2f(1.0f, 1.0f);
        glColor3f(0.36f, 0.78f, 0.88f);
        glVertex2f(1.0f, 0.0f);  glVertex2f(-1.0f, 0.0f);
    glEnd();
    glColor3f(0.44f, 0.83f, 0.91f);
    college_drawEllipsePoly(-0.28f, 0.72f, 0.30f, 0.010f, 80);
    college_drawEllipsePoly(0.12f, 0.66f, 0.22f, 0.008f, 80);
    college_drawEllipsePoly(0.58f, 0.74f, 0.18f, 0.008f, 80);
}

void college_drawCloud(float tx, float ty, float sc) {
    glPushMatrix();
    glTranslatef(tx, ty, 0.0f);
    glScalef(sc, sc, 1.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    college_drawCirclePoly(-0.08f, 0.00f, 0.068f, 120);
    college_drawCirclePoly(0.00f, 0.00f, 0.090f, 120);
    college_drawCirclePoly(0.09f, 0.00f, 0.075f, 120);
    college_drawCirclePoly(0.18f, 0.00f, 0.058f, 120);
    college_drawCirclePoly(-0.03f, 0.055f, 0.065f, 120);
    college_drawCirclePoly(0.06f, 0.068f, 0.080f, 120);
    college_drawCirclePoly(0.14f, 0.048f, 0.060f, 120);
    college_fillRect(-0.16f, -0.068f, 0.37f, 0.068f);
    glPopMatrix();
}

float college_wrapCloud(float baseX) {
    float x = baseX + college_cloudOffset;
    while (x > 1.4f) x -= 2.8f;
    while (x < -1.4f) x += 2.8f;
    return x;
}

void college_drawGround() {
    glColor3f(0.28f, 0.70f, 0.20f);
    college_fillRect(-1.0f, -1.0f, 2.0f, 1.02f);
    glColor3f(0.22f, 0.60f, 0.16f);
    college_fillRect(-1.0f, 0.00f, 2.0f, 0.032f);
}

void college_drawRoad() {
    glColor3f(0.30f, 0.30f, 0.32f);
    college_fillQuad(-0.18f, 0.02f, 0.18f, 0.02f, 0.70f, -1.00f, -0.70f, -1.00f);
    glColor3f(0.82f, 0.77f, 0.63f);
    college_fillQuad(-0.22f, 0.02f, -0.18f, 0.02f, -0.70f, -1.00f, -0.80f, -1.00f);
    college_fillQuad(0.18f, 0.02f, 0.22f, 0.02f, 0.80f, -1.00f, 0.70f, -1.00f);
    glColor3f(0.95f, 0.95f, 0.95f);
    for (int i = 0; i < 8; i++) {
        float t = (float)i / 8;
        float y1 = 0.02f - t * 1.02f;
        float y2 = y1 - (0.046f + t * 0.040f);
        float hw = 0.015f + t * 0.032f;
        college_fillQuad(-hw, y1, hw, y1, hw, y2, -hw, y2);
    }
}

void college_drawTree(float tx, float ty, float sc) {
    glPushMatrix();
    glTranslatef(tx, ty, 0.0f);
    glScalef(sc, sc, 1.0f);
    glColor3f(0.38f, 0.22f, 0.06f);
    college_fillRect(-0.040f, -0.38f, 0.080f, 0.28f);
    glColor3f(0.09f, 0.42f, 0.08f);
    college_drawCirclePoly(0.00f, -0.03f, 0.210f, 120);
    glColor3f(0.14f, 0.54f, 0.12f);
    college_drawCirclePoly(0.00f, 0.05f, 0.195f, 120);
    college_drawCirclePoly(-0.07f, 0.09f, 0.150f, 120);
    college_drawCirclePoly(0.07f, 0.09f, 0.155f, 120);
    glColor3f(0.20f, 0.68f, 0.16f);
    college_drawCirclePoly(0.00f, 0.14f, 0.160f, 120);
    college_drawCirclePoly(0.00f, 0.23f, 0.120f, 120);
    glColor3f(0.28f, 0.76f, 0.22f);
    college_drawCirclePoly(0.00f, 0.30f, 0.082f, 120);
    glPopMatrix();
}

void college_drawBuilding() {
    glLoadIdentity();
    glColor3f(0.62f, 0.07f, 0.07f);
    college_drawRectangle(-0.54f, 0.0f, 0.54f, 0.58f);
    glColor3f(0.62f, 0.07f, 0.07f);
    for (int r = 0; r < 7; r++)
        college_drawRectangle(-0.54f, 0.05f + r * 0.076f, 0.54f, 0.057f + r * 0.076f);
    glColor3f(0.50f, 0.05f, 0.05f);
    college_drawRectangle(-0.54f, 0.255f, 0.54f, 0.277f);

    glColor3f(0.92f, 0.48f, 0.25f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.56f, 0.58f); glVertex2f(0.56f, 0.58f);
        glVertex2f(0.30f, 0.90f);  glVertex2f(-0.30f, 0.90f);
    glEnd();
    glColor3f(1.0f, 0.93f, 0.75f);
    glLineWidth(9.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.56f, 0.60f); glVertex2f(0.56f, 0.60f);
        glVertex2f(-0.30f, 0.90f); glVertex2f(0.30f, 0.90f);
    glEnd();

    glColor3f(0.62f, 0.07f, 0.07f);
    college_drawTriangle(-0.20f, 0.590f, 0.20f, 0.590f, 0.00f, 0.875f);
    college_drawRectangle(-0.52f, 0.570f, 0.52f, 0.595f);

    glColor3f(1.0f, 0.93f, 0.75f);
    glLineWidth(20.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.20f, 0.590f); glVertex2f(0.00f, 0.875f);
        glVertex2f(0.20f, 0.590f);  glVertex2f(0.00f, 0.875f);
    glEnd();

    glColor3f(0.62f, 0.07f, 0.07f);
    college_drawRectangle(-0.56f, 0.550f, 0.56f, 0.594f);
    college_drawRectangle(-0.175f, 0.00f, 0.175f, 0.560f);
    college_drawRectangle(-0.205f, 0.450f, 0.205f, 0.532f);

    glColor3f(1.0f, 1.0f, 1.0f);
    {
        float by = 0.460f, bh = 0.054f, th = 0.009f;
        float bx = -0.150f, lw = 0.036f, gap = 0.010f;
        college_drawRectangle(bx, by + bh - th, bx + lw, by + bh);
        college_drawRectangle(bx, by, bx + lw, by + th);
        college_drawRectangle(bx, by, bx + th, by + bh); bx += lw + gap;
        college_drawRectangle(bx, by + bh - th, bx + lw, by + bh);
        college_drawRectangle(bx, by, bx + lw, by + th);
        college_drawRectangle(bx, by, bx + th, by + bh);
        college_drawRectangle(bx + lw - th, by, bx + lw, by + bh); bx += lw + gap;
        college_drawRectangle(bx, by, bx + lw, by + th);
        college_drawRectangle(bx, by, bx + th, by + bh); bx += lw + gap;
        college_drawRectangle(bx, by, bx + lw, by + th);
        college_drawRectangle(bx, by, bx + th, by + bh); bx += lw + gap;
        college_drawRectangle(bx, by + bh - th, bx + lw, by + bh);
        college_drawRectangle(bx, by + bh / 2 - th / 2, bx + lw * 0.78f, by + bh / 2 + th / 2);
        college_drawRectangle(bx, by, bx + lw, by + th);
        college_drawRectangle(bx, by, bx + th, by + bh); bx += lw + gap;
        college_drawRectangle(bx, by + bh - th, bx + lw, by + bh);
        college_drawRectangle(bx, by, bx + lw, by + th);
        college_drawRectangle(bx, by, bx + th, by + bh);
        college_drawRectangle(bx + lw - th, by, bx + lw, by + bh * 0.48f);
        college_drawRectangle(bx + lw * 0.44f, by + bh * 0.24f - th / 2, bx + lw + th, by + bh * 0.24f + th / 2); bx += lw + gap;
        college_drawRectangle(bx, by + bh - th, bx + lw, by + bh);
        college_drawRectangle(bx, by + bh / 2 - th / 2, bx + lw * 0.78f, by + bh / 2 + th / 2);
        college_drawRectangle(bx, by, bx + lw, by + th);
        college_drawRectangle(bx, by, bx + th, by + bh);
    }

    glColor3f(0.55f, 0.80f, 0.92f);
    college_drawArch(0.00f, 0.310f, 0.128f, 0.145f, 80);
    glColor3f(0.84f, 0.76f, 0.60f);
    college_drawRectangle(-0.110f, 0.005f, 0.110f, 0.167f);
    glColor3f(0.76f, 0.68f, 0.52f);
    college_drawRectangle(-0.004f, 0.005f, 0.004f, 0.167f);
    glColor3f(0.80f, 0.72f, 0.56f);
    college_drawRectangle(-0.100f, 0.092f, -0.010f, 0.157f);
    college_drawRectangle(0.010f, 0.092f, 0.100f, 0.157f);
    college_drawRectangle(-0.100f, 0.015f, -0.010f, 0.081f);
    college_drawRectangle(0.010f, 0.015f, 0.100f, 0.081f);

    float uwx[4] = {-0.430f, -0.248f, 0.248f, 0.430f};
    for (int i = 0; i < 4; i++) {
        float wx = uwx[i];
        glColor3f(0.93f, 0.87f, 0.72f);
        college_drawArch(wx, 0.405f, 0.055f, 0.095f, 80);
        glColor3f(0.52f, 0.78f, 0.90f);
        college_drawArch(wx, 0.400f, 0.045f, 0.082f, 80);
        glColor3f(0.93f, 0.87f, 0.72f);
        college_drawRectangle(wx - 0.003f, 0.320f, wx + 0.003f, 0.395f);
        college_drawRectangle(wx - 0.045f, 0.350f, wx + 0.045f, 0.358f);
        glColor3f(0.72f, 0.10f, 0.10f);
        college_drawRectangle(wx - 0.060f, 0.305f, wx + 0.060f, 0.318f);
    }
    float lwx[4] = {-0.430f, -0.248f, 0.248f, 0.430f};
    for (int i = 0; i < 4; i++) {
        float wx = lwx[i];
        glColor3f(0.93f, 0.87f, 0.72f);
        college_drawArch(wx, 0.175f, 0.055f, 0.095f, 80);
        glColor3f(0.52f, 0.78f, 0.90f);
        college_drawArch(wx, 0.170f, 0.045f, 0.082f, 80);
        glColor3f(0.93f, 0.87f, 0.72f);
        college_drawRectangle(wx - 0.003f, 0.090f, wx + 0.003f, 0.165f);
        college_drawRectangle(wx - 0.045f, 0.120f, wx + 0.045f, 0.128f);
        glColor3f(0.72f, 0.10f, 0.10f);
        college_drawRectangle(wx - 0.060f, 0.075f, wx + 0.060f, 0.088f);
    }
    glColor3f(0.93f, 0.87f, 0.72f);
    college_drawRectangle(-0.170f, -0.022f, 0.170f, -0.000f);
    college_drawRectangle(-0.205f, -0.044f, 0.205f, -0.022f);
    college_drawRectangle(-0.240f, -0.066f, 0.240f, -0.044f);
}

void college_drawGirl() {
    glPushMatrix();
    glTranslatef(college_girlX, -0.38f, 0.0f);
    glScalef(0.70f * college_girlScale, 0.70f * college_girlScale, 1.0f);

    glColor3f(0.2f, 0.2f, 0.2f);
    college_drawEllipsePoly(0.06f, -0.78f, 0.18f, 0.028f, 80);

    glPushMatrix();
    glTranslatef(-0.034f, -0.365f, 0.0f);
    glRotatef(college_legAngle, 0.0f, 0.0f, 1.0f);
    glColor3f(0.95f, 0.95f, 0.95f);
    college_drawRectangle(-0.034f, 0.0f, 0.034f, -0.355f);
    glColor3f(0.18f, 0.27f, 0.70f);
    college_drawRectangle(-0.034f, -0.024f, 0.034f, 0.000f);
    college_drawRectangle(-0.034f, -0.056f, 0.034f, -0.044f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.054f, -0.365f, 0.0f);
    glRotatef(-college_legAngle, 0.0f, 0.0f, 1.0f);
    glColor3f(0.95f, 0.95f, 0.95f);
    college_drawRectangle(-0.034f, 0.0f, 0.034f, -0.355f);
    glColor3f(0.18f, 0.27f, 0.70f);
    college_drawRectangle(-0.034f, -0.024f, 0.034f, 0.000f);
    college_drawRectangle(-0.034f, -0.056f, 0.034f, -0.044f);
    glPopMatrix();

    glColor3f(0.08f, 0.10f, 0.28f);
    college_drawEllipsePoly(-0.052f, -0.740f, 0.066f, 0.034f, 100);
    college_drawEllipsePoly(0.056f, -0.740f, 0.066f, 0.034f, 100);

    glColor3f(0.10f, 0.14f, 0.50f);
    college_fillQuad(-0.132f, -0.100f, 0.132f, -0.100f,
                     0.188f, -0.398f, -0.188f, -0.398f);
    glColor3f(0.07f, 0.10f, 0.40f);
    for (int p = -3; p <= 3; p++) {
        float px = p * 0.042f;
        college_fillQuad(px - 0.006f, -0.105f, px + 0.006f, -0.105f,
                         px + 0.010f, -0.393f, px - 0.010f, -0.393f);
    }

    glColor3f(0.93f, 0.93f, 0.94f);
    college_drawRectangle(-0.126f, -0.100f, 0.126f, 0.265f);
    glColor3f(0.84f, 0.84f, 0.87f);
    college_drawRectangle(-0.126f, -0.100f, -0.102f, 0.265f);
    college_drawRectangle(0.102f, -0.100f, 0.126f, 0.265f);
    glColor3f(0.88f, 0.88f, 0.90f);
    college_drawTriangle(-0.046f, 0.265f, 0.046f, 0.265f, 0.000f, 0.145f);

    glPushMatrix();
    glTranslatef(-0.145f, 0.200f, 0.0f);
    glRotatef(-college_legAngle * 0.8f, 0.0f, 0.0f, 1.0f);
    glColor3f(0.93f, 0.79f, 0.64f);
    college_drawRectangle(-0.040f, 0.0f, 0.000f, -0.275f);
    college_drawRectangle(-0.040f, -0.280f, 0.000f, -0.400f);
    glColor3f(0.15f, 0.28f, 0.70f);
    college_drawRectangle(-0.085f, -0.398f, 0.045f, -0.196f);
    glColor3f(0.10f, 0.20f, 0.55f);
    college_drawRectangle(-0.083f, -0.396f, -0.070f, -0.198f);
    glColor3f(0.93f, 0.91f, 0.87f);
    college_drawRectangle(0.040f, -0.396f, 0.045f, -0.198f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.125f, 0.200f, 0.0f);
    glRotatef(college_legAngle * 0.8f, 0.0f, 0.0f, 1.0f);
    glColor3f(0.93f, 0.79f, 0.64f);
    college_drawRectangle(0.000f, 0.0f, 0.040f, -0.275f);
    glPopMatrix();

    glColor3f(0.92f, 0.30f, 0.50f);
    college_drawRectangle(-0.087f, -0.092f, 0.103f, 0.256f);
    college_drawSemiPoly(0.008f, 0.256f, 0.095f, 60);
    glColor3f(0.87f, 0.24f, 0.44f);
    college_drawRectangle(-0.080f, -0.078f, 0.090f, 0.040f);
    glColor3f(0.76f, 0.17f, 0.34f);
    college_drawRectangle(-0.080f, 0.040f, 0.090f, 0.049f);
    glColor3f(0.84f, 0.20f, 0.40f);
    college_drawRectangle(-0.038f, 0.260f, 0.032f, 0.300f);
    glColor3f(0.87f, 0.22f, 0.42f);
    college_drawRectangle(0.058f, -0.018f, 0.078f, 0.256f);
    college_fillQuad(-0.112f, 0.185f, -0.092f, 0.185f,
                     0.060f, -0.018f, 0.040f, -0.018f);

    glColor3f(0.07f, 0.05f, 0.06f);
    college_drawCirclePoly(0.00f, 0.425f, 0.130f, 120);

    glColor3f(1.0f, 0.82f, 0.0f);
    college_drawCirclePoly(0.000f, 0.500f, 0.020f, 60);

    glColor3f(0.07f, 0.05f, 0.06f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.020f, 0.485f); glVertex2f(0.020f, 0.485f);
        glVertex2f(0.050f, 0.430f);  glVertex2f(0.060f, 0.340f);
        glVertex2f(0.045f, 0.240f);  glVertex2f(0.000f, 0.180f);
        glVertex2f(-0.045f, 0.240f); glVertex2f(-0.060f, 0.340f);
        glVertex2f(-0.050f, 0.430f);
    glEnd();

    glPopMatrix();
}

void college_drawInstructions() {
    glColor4f(0.0f, 0.0f, 0.0f, 0.55f);
    glBegin(GL_QUADS);
        glVertex2f(-1.00f, -1.00f);
        glVertex2f(-0.45f, -1.00f);
        glVertex2f(-0.45f, -0.60f);
        glVertex2f(-1.00f, -0.60f);
    glEnd();

    glColor3f(1.0f, 1.0f, 0.0f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(-1.00f, -1.00f);
        glVertex2f(-0.45f, -1.00f);
        glVertex2f(-0.45f, -0.60f);
        glVertex2f(-1.00f, -0.60f);
    glEnd();

    glColor3f(1.0f, 1.0f, 0.0f);
    glRasterPos2f(-0.97f, -0.66f);
    const char* title = "[ Controls ]";
    for (int i = 0; title[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, title[i]);

    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos2f(-0.97f, -0.74f);
    const char* line1 = "UP Arrow   : Start";
    for (int i = 0; line1[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line1[i]);

    glRasterPos2f(-0.97f, -0.82f);
    const char* line2 = "DOWN Arrow : Pause";
    for (int i = 0; line2[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line2[i]);

    glRasterPos2f(-0.97f, -0.90f);
    const char* line3 = "Mouse:Left=Play   ";
    for (int i = 0; line3[i] != '\0'; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, line3[i]);
}

void displayCollege() {
    glClear(GL_COLOR_BUFFER_BIT);
    glPushMatrix();

    college_drawSky();

    college_drawCloud(college_wrapCloud(-0.68f), 0.77f, 0.90f);
    college_drawCloud(college_wrapCloud(-0.32f), 0.88f, 0.66f);
    college_drawCloud(college_wrapCloud(0.08f), 0.83f, 0.74f);
    college_drawCloud(college_wrapCloud(0.46f), 0.79f, 0.84f);
    college_drawCloud(college_wrapCloud(0.76f), 0.70f, 0.64f);
    college_drawCloud(college_wrapCloud(0.60f), 0.91f, 0.52f);
    college_drawCloud(college_wrapCloud(-0.90f), 0.86f, 0.56f);

    college_drawGround();
    college_drawRoad();

    college_drawTree(-0.90f, 0.00f, 1.08f);
    college_drawTree(-0.96f, -0.20f, 0.76f);
    college_drawTree(0.88f, 0.00f, 1.02f);
    college_drawTree(0.95f, -0.20f, 0.74f);

    glPushMatrix();
    glTranslatef(0.00f, 0.03f, 0.0f);
    glScalef(0.88f, 0.88f, 1.0f);
    college_drawBuilding();

    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
        glVertex2f(-0.004f, 0.230f); glVertex2f(0.004f, 0.230f);
        glVertex2f(0.004f, 0.438f);  glVertex2f(-0.004f, 0.438f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(-0.126f, 0.300f); glVertex2f(0.126f, 0.300f);
        glVertex2f(0.126f, 0.320f);  glVertex2f(-0.126f, 0.320f);
    glEnd();
    glColor3f(1.0f, 0.96f, 0.85f);
    glBegin(GL_POLYGON);
        glVertex2f(-0.13f, 0.160f); glVertex2f(0.13f, 0.160f);
        glVertex2f(0.13f, 0.190f);  glVertex2f(-0.13f, 0.190f);
    glEnd();
    glBegin(GL_POLYGON);
        glVertex2f(-0.145f, 0.190f); glVertex2f(0.145f, 0.190f);
        glVertex2f(0.145f, 0.230f);  glVertex2f(-0.145f, 0.230);
            glEnd();
    glPopMatrix();

    college_drawGirl();
    college_drawInstructions();

    glPopMatrix();
    glFlush();
    glutSwapBuffers();
}

void updateCollege() {
    if (college_animationRunning) {
        if (college_girlX > 0.05f) {
            college_girlX -= 0.008f;
            college_girlScale = 0.40f + 0.60f * (college_girlX / 0.75f);
            college_legAngle += 8.0f * college_legDir;
            if (college_legAngle > 25.0f) { college_legAngle = 25.0f; college_legDir = -1; }
            if (college_legAngle < -25.0f) { college_legAngle = -25.0f; college_legDir = 1; }
        } else {
            college_legAngle = 0.0f;
        }
        college_cloudOffset += 0.003f;
        if (college_cloudOffset > 2.8f) college_cloudOffset -= 2.8f;
    }
}
// SCENE 3: UNIVERSITY
static float uni_cloudMove = 0.0;
static float uni_lightIntensity = 1.0;
static bool uni_lightDim = false;
static float uni_cloudX[5] = {-1.2, -1.8, -2.4, -3.0, -3.6};
static float uni_cloudY[5] = {0.85, 0.90, 0.88, 0.92, 0.86};
static float uni_cloudSpeed = 0.002;
static float uni_girlX = 0.0;
static float uni_girlY = -0.15;
static bool uni_moveUp = false;
static bool uni_moveDown = false;
static float uni_leafMove = 0.0;
static bool uni_lampOn = true;
static bool uni_windowLightOn = false;

void uni_rect(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void uni_circle(float cx, float cy, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 100; i++) {
        float a = 2 * 3.1416 * i / 100;
        glVertex2f(cx + r * cos(a), cy + r * sin(a));
    }
    glEnd();
}

void uni_text(float x, float y, const char *s) {
    glRasterPos2f(x, y);
    for (int i = 0; s[i]; i++)
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, s[i]);
}

void uni_drawStrokeText(float x, float y, float scale, const char *s) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(scale, scale, scale);
    for (int i = 0; s[i]; i++)
        glutStrokeCharacter(GLUT_STROKE_ROMAN, s[i]);
    glPopMatrix();
}

void uni_windowBlock(float x1, float y1, float x2, float y2, bool isDoorGlass = false) {
    glColor3f(0, 0, 0);
    uni_rect(x1, y1, x2, y2);

    if (isDoorGlass) {
        if (uni_windowLightOn)
            glColor3f(1.0, 0.9, 0.4);
        else
            glColor3f(0.40, 0.70, 0.95);
    } else {
        if (uni_windowLightOn)
            glColor3f(1.0, 0.9, 0.4);
        else
            glColor3f(0.40, 0.70, 0.95);
    }
    uni_rect(x1 + 0.005, y1 + 0.005, x2 - 0.005, y2 - 0.005);

    glColor3f(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2f((x1 + x2) / 2, y1); glVertex2f((x1 + x2) / 2, y2);
    glVertex2f(x1, (y1 + y2) / 2); glVertex2f(x2, (y1 + y2) / 2);
    glEnd();
}

void uni_background() {
    glColor3f(0.55, 0.80, 1.0);
    uni_rect(-1, 0, 1, 1);
    glColor3f(0.30, 0.75, 0.30);
    uni_rect(-1, -1, 1, 0);
}

void uni_path() {
    glColor3f(0.90, 0.85, 0.80);
    glBegin(GL_QUADS);
    glVertex2f(-0.35, -1);
    glVertex2f(0.35, -1);
    glVertex2f(0.12, 0);
    glVertex2f(-0.12, 0);
    glEnd();
}

void uni_logo() {
    float cx = 0.0, cy = 0.88;
    float r = 0.05;
    glColor3f(0.0, 0.2, 0.8);
    uni_circle(cx, cy, r);
    glColor3f(1, 1, 1);
    uni_circle(cx, cy, r - 0.008);
    glColor3f(0.1, 0.1, 0.8);
    uni_rect(cx - 0.02, cy - 0.02, cx, cy + 0.03);
    uni_rect(cx, cy - 0.02, cx + 0.02, cy + 0.03);
    glColor3f(1, 1, 1);
    glBegin(GL_LINES);
    glVertex2f(cx, cy - 0.015);
    glVertex2f(cx, cy + 0.025);
    glEnd();
}

void uni_drawWindowGrid(float x1, float y1, float x2, float y2) {
    glPushAttrib(GL_CURRENT_BIT);
    glColor3f(0, 0, 0);
    glBegin(GL_LINES);
    float xm = (x1 + x2) / 2;
    float ym = (y1 + y2) / 2;
    glVertex2f(xm, y1); glVertex2f(xm, y2);
    glVertex2f(x1, ym); glVertex2f(x2, ym);
    glEnd();
    glPopAttrib();
}
void uni_windowBlockWithLight(float x1, float y1, float x2, float y2) {
    // Border (black)
    glColor3f(0, 0, 0);
    uni_rect(x1, y1, x2, y2);

    // Inner glass with light control
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.95);
    uni_rect(x1 + 0.005, y1 + 0.005, x2 - 0.005, y2 - 0.005);

    // Window grid (cross lines)
    glColor3f(0, 0, 0);
    glBegin(GL_LINES);
    // Vertical line
    glVertex2f((x1 + x2) / 2, y1);
    glVertex2f((x1 + x2) / 2, y2);
    // Horizontal line
    glVertex2f(x1, (y1 + y2) / 2);
    glVertex2f(x2, (y1 + y2) / 2);
    glEnd();
}

void uni_building()
{
    glColor3f(0.95, 0.86, 0.72);
    uni_rect(-0.65, 0.10, 0.65, 0.75);
    glColor3f(0.93, 0.83, 0.68);
    uni_rect(-1.05, 0, -0.65, 0.60);
    uni_rect(0.65, 0, 1.05, 0.60);
    glColor3f(0.95, 0.86, 0.72);
    uni_rect(-0.65, 0, -0.18, 0.60);
    uni_rect(0.18, 0, 0.65, 0.60);
    glColor3f(0.95, 0.86, 0.72);
    uni_rect(-0.18, 0, 0.18, 0.65);

    // Window 1 - Left
    glColor3f(0, 0, 0);
    uni_rect(-0.165, 0.33, -0.06, 0.63);
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.90);
    uni_rect(-0.162, 0.333, -0.063, 0.627);
    uni_drawWindowGrid(-0.165, 0.33, -0.06, 0.63);

    // Window 2 - Middle
    glColor3f(0, 0, 0);
    uni_rect(-0.055, 0.33, 0.055, 0.63);
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.90);
    uni_rect(-0.052, 0.333, 0.052, 0.627);
    uni_drawWindowGrid(-0.055, 0.33, 0.055, 0.63);

    // Window 3 - Right
    glColor3f(0, 0, 0);
    uni_rect(0.06, 0.33, 0.165, 0.63);
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.90);
    uni_rect(0.063, 0.333, 0.162, 0.627);
    uni_drawWindowGrid(0.06, 0.33, 0.165, 0.63);

    // Window borders
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.165, 0.33); glVertex2f(-0.06, 0.33);
    glVertex2f(-0.06, 0.63); glVertex2f(-0.165, 0.63);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.055, 0.33); glVertex2f(0.055, 0.33);
    glVertex2f(0.055, 0.63); glVertex2f(-0.055, 0.63);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.06, 0.33); glVertex2f(0.165, 0.33);
    glVertex2f(0.165, 0.63); glVertex2f(0.06, 0.63);
    glEnd();

    // Window 1 - Left Bottom
    glColor3f(0, 0, 0);
    uni_rect(-0.165, 0.02, -0.06, 0.31);
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.90);
    uni_rect(-0.162, 0.023, -0.063, 0.307);
    uni_drawWindowGrid(-0.165, 0.02, -0.06, 0.31);

    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.165, 0.02); glVertex2f(-0.06, 0.02);
    glVertex2f(-0.06, 0.31); glVertex2f(-0.165, 0.31);
    glEnd();

    // Window 2 - Middle Bottom
    glColor3f(0, 0, 0);
    uni_rect(-0.055, 0.02, 0.055, 0.31);
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.90);
    uni_rect(-0.052, 0.023, 0.052, 0.307);
    uni_drawWindowGrid(-0.055, 0.02, 0.055, 0.31);

    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.055, 0.02); glVertex2f(0.055, 0.02);
    glVertex2f(0.055, 0.31); glVertex2f(-0.055, 0.31);
    glEnd();

    // Window 3 - Right Bottom
    glColor3f(0, 0, 0);
    uni_rect(0.06, 0.02, 0.165, 0.31);
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.90);
    uni_rect(0.063, 0.023, 0.162, 0.307);
    uni_drawWindowGrid(0.06, 0.02, 0.165, 0.31);

    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.06, 0.02); glVertex2f(0.165, 0.02);
    glVertex2f(0.165, 0.31); glVertex2f(0.06, 0.31);
    glEnd();

    //  ROOF
    glColor3f(0.85, 0.75, 0.60);
    glBegin(GL_TRIANGLES);
    glVertex2f(-0.50, 0.75);
    glVertex2f(0.50, 0.75);
    glVertex2f(0, 0.95);
    glEnd();

    float y = 0.15;
    // Left wing windows
    uni_windowBlockWithLight(-0.98, y, -0.84, y + 0.16);
    uni_windowBlockWithLight(-0.82, y, -0.68, y + 0.16);
    uni_windowBlockWithLight(-0.58, y, -0.46, y + 0.16);
    uni_windowBlockWithLight(-0.38, y, -0.25, y + 0.16);

    // Right wing windows
    uni_windowBlockWithLight(0.25, y, 0.38, y + 0.16);
    uni_windowBlockWithLight(0.47, y, 0.59, y + 0.16);
    uni_windowBlockWithLight(0.65, y, 0.78, y + 0.16);
    uni_windowBlockWithLight(0.80, y, 0.93, y + 0.16);

    y = 0.35;
    // Left wing windows
    uni_windowBlockWithLight(-0.98, y, -0.84, y + 0.16);
    uni_windowBlockWithLight(-0.82, y, -0.68, y + 0.16);
    uni_windowBlockWithLight(-0.58, y, -0.46, y + 0.16);
    uni_windowBlockWithLight(-0.38, y, -0.25, y + 0.16);

    // Right wing windows
    uni_windowBlockWithLight(0.25, y, 0.38, y + 0.16);
    uni_windowBlockWithLight(0.47, y, 0.59, y + 0.16);
    uni_windowBlockWithLight(0.65, y, 0.78, y + 0.16);
    uni_windowBlockWithLight(0.80, y, 0.93, y + 0.16);

    y = 0.55;
    // Left wing windows
    uni_windowBlockWithLight(-0.58, y, -0.46, y + 0.16);
    uni_windowBlockWithLight(-0.38, y, -0.25, y + 0.16);

    // Right wing windows
    uni_windowBlockWithLight(0.25, y, 0.38, y + 0.16);
    uni_windowBlockWithLight(0.47, y, 0.59, y + 0.16);

    //  DOOR with LIGHT CONTROLLED GLASS
    float x1 = -0.08, x2 = 0.08, y1 = 0.00, y2 = 0.25;
    float mid = (x1 + x2) / 2.0;

    // Door frames (wood)
    glColor3f(0.40, 0.25, 0.10);
    uni_rect(x1, y1, mid, y2);
    uni_rect(mid, y1, x2, y2);

    // Center divider
    glColor3f(0, 0, 0);
    uni_rect(mid - 0.004, y1, mid + 0.002, y2);

    // LEFT GLASS Border
    glColor3f(0, 0, 0);
    uni_rect(-0.057, 0.098, -0.013, 0.182);

    // LEFT GLASS Inner (Light ON/OFF)
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.95);
    uni_rect(-0.055, 0.10, -0.015, 0.18);

    // RIGHT GLASS Border
    glColor3f(0, 0, 0);
    uni_rect(0.013, 0.095, 0.058, 0.182);

    // RIGHT GLASS Inner (Light ON/OFF)
    if (uni_windowLightOn)
        glColor3f(1.0, 0.9, 0.4);
    else
        glColor3f(0.40, 0.70, 0.95);
    uni_rect(0.016, 0.10, 0.055, 0.18);

    // AIUB Text
    glColor3f(0, 0, 0);
    uni_text(-0.04, 0.78, "AIUB");
}

void uni_stairs() {
    float left = -0.16, right = 0.16;
    float h = 0.02;
    float y = -0.15;
    float r = 0.82, g = 0.72, b = 0.55;
    for (int i = 0; i < 8; i++) {
        glColor3f(r, g, b);
        uni_rect(left, y, right, y + h);
        glColor3f(0, 0, 0);
        glBegin(GL_LINE_LOOP);
        glVertex2f(left, y); glVertex2f(right, y);
        glVertex2f(right, y + h); glVertex2f(left, y + h);
        glEnd();
        y += h;
    }
    glColor3f(r, g, b);
    uni_rect(-0.19, -0.15, -0.16, 0.01);
    uni_rect(0.16, -0.15, 0.19, 0.01);
    glColor3f(0, 0, 0);
    glBegin(GL_LINE_LOOP);
    glVertex2f(-0.19, -0.15); glVertex2f(-0.16, -0.15);
    glVertex2f(-0.16, 0.01); glVertex2f(-0.19, 0.01);
    glEnd();
    glBegin(GL_LINE_LOOP);
    glVertex2f(0.16, -0.15); glVertex2f(0.19, -0.15);
    glVertex2f(0.19, 0.01); glVertex2f(0.16, 0.01);
    glEnd();
}

void uni_signboard() {
    glColor3f(0.55, 0.40, 0.25);
    uni_rect(0.25, -0.45, 0.65, -0.10);
    glColor3f(0.90, 0.82, 0.68);
    uni_rect(0.27, -0.43, 0.63, -0.12);
    uni_rect(0.25, -0.10, 0.65, -0.07);
    glColor3f(0, 0, 0);
    uni_drawStrokeText(0.30, -0.22, 0.00025, "PRAESIDIUM");
    uni_drawStrokeText(0.30, -0.30, 0.00025, "DISCIPLINA");
    uni_drawStrokeText(0.30, -0.38, 0.00025, "CIVITATIS");
}

void uni_tree(float x, float y) {
    glColor3f(0.45, 0.25, 0.10);
    uni_rect(x - 0.02, y, x + 0.02, y + 0.20);
    glColor3f(0.10, 0.60, 0.10);
    uni_circle(x, y + 0.25, 0.06);
    uni_circle(x - 0.05, y + 0.22, 0.05);
    uni_circle(x + 0.05, y + 0.22, 0.05);
}

void uni_rightlamp() {
    glColor3f(0, 0, 0);
    uni_rect(0.67, -0.65, 0.69, 0.45);
    uni_circle(0.68, -0.67, 0.03);
    uni_rect(0.665, 0.45, 0.695, 0.50);
    glBegin(GL_POLYGON);
    glVertex2f(0.64, 0.50); glVertex2f(0.72, 0.50);
    glVertex2f(0.70, 0.56); glVertex2f(0.66, 0.56);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);
    glBegin(GL_POLYGON);
    glVertex2f(0.65, 0.35); glVertex2f(0.71, 0.35);
    glVertex2f(0.69, 0.50); glVertex2f(0.67, 0.50);
    glEnd();
    if (uni_lampOn)
        glColor3f(1.0 * uni_lightIntensity, 0.9 * uni_lightIntensity, 0.4 * uni_lightIntensity);
    else
        glColor3f(0.2, 0.2, 0.2);
    uni_rect(0.665, 0.39, 0.695, 0.47);
}

void uni_leftLamp() {
    glColor3f(0, 0, 0);
    uni_rect(-0.78, -0.45, -0.76, 0.10);
    uni_circle(-0.77, -0.47, 0.025);
    uni_rect(-0.785, 0.10, -0.755, 0.14);
    glBegin(GL_POLYGON);
    glVertex2f(-0.80, 0.14); glVertex2f(-0.74, 0.14);
    glVertex2f(-0.75, 0.19); glVertex2f(-0.79, 0.19);
    glEnd();
    glColor3f(0.1, 0.1, 0.1);
    glBegin(GL_POLYGON);
    glVertex2f(-0.795, 0.02); glVertex2f(-0.745, 0.02);
    glVertex2f(-0.755, 0.14); glVertex2f(-0.785, 0.14);
    glEnd();
    if (uni_lampOn)
        glColor3f(1.0 * uni_lightIntensity, 0.9 * uni_lightIntensity, 0.4 * uni_lightIntensity);
    else
        glColor3f(0.2, 0.2, 0.2);
    uni_rect(-0.782, 0.05, -0.758, 0.12);
}

void uni_girlStudent() {
    glPushMatrix();
    glTranslatef(uni_girlX, uni_girlY, 0);
    glColor3f(1.0, 0.4, 0.7);
    uni_rect(-0.05, -0.25, 0.05, -0.10);
    glColor3f(0.15, 0.08, 0.03);
    uni_circle(0.0, -0.03, 0.025);
    glBegin(GL_POLYGON);
    glVertex2f(-0.025, -0.05); glVertex2f(0.025, -0.05);
    glVertex2f(0.018, -0.13); glVertex2f(-0.018, -0.13);
    glEnd();
    glColor3f(0.95, 0.86, 0.72);
    uni_rect(-0.03, -0.205, 0.03, -0.155);
    glColor3f(0, 0, 0);
    uni_circle(0.0, -0.03, 0.018);
    glColor3f(0.2, 0.3, 0.8);
    uni_rect(-0.035, -0.45, -0.005, -0.25);
    uni_rect(0.005, -0.45, 0.035, -0.25);
    glColor3f(1, 1, 1);
    uni_rect(-0.035, -0.50, -0.005, -0.45);
    uni_rect(0.005, -0.50, 0.035, -0.45);
    glPopMatrix();
}

void uni_cloud(float x, float y) {
    glColor3f(1, 1, 1);
    uni_circle(x - 0.05, y, 0.05);
    uni_circle(x + 0.05, y, 0.05);
    uni_circle(x, y + 0.04, 0.05);
}

void displayUniversity() {
    glClear(GL_COLOR_BUFFER_BIT);

    uni_background();
    for (int i = 0; i < 5; i++) {
        uni_cloud(uni_cloudX[i], uni_cloudY[i]);
    }
    uni_path();
    uni_building();
    uni_logo();

    glPushMatrix();
    glTranslatef(0.6, -0.35, 0.0);
    glScalef(1.8, 1.8, 1.0);
    uni_tree(0.0, 0.0);
    glPopMatrix();

    uni_signboard();
    uni_rightlamp();
    uni_leftLamp();
    uni_girlStudent();
    uni_stairs();

    glutSwapBuffers();
}
void updateUniversity(int value) {
    if (uni_moveUp)
        uni_girlY += 0.02;
    if (uni_moveDown)
        uni_girlY -= 0.02;

    float doorLeft = -0.08, doorRight = 0.08, doorBottom = 0.0, doorTop = 0.25;
    bool collision = (uni_girlX + 0.05 > doorLeft) && (uni_girlX - 0.05 < doorRight) &&
                     (uni_girlY + 0.10 > doorBottom) && (uni_girlY - 0.10 < doorTop);
    if (collision) {
        if (uni_moveUp) uni_girlY -= 0.02;
        if (uni_moveDown) uni_girlY += 0.02;
    }

    if (uni_girlY > -0.15) uni_girlY = -0.15;

    for (int i = 0; i < 5; i++) {
        uni_cloudX[i] += uni_cloudSpeed;
        if (uni_cloudX[i] > 1.2) uni_cloudX[i] = -1.5;
    }

    if (uni_lightDim)
        uni_lightIntensity -= 0.01;
    else
        uni_lightIntensity += 0.01;
    if (uni_lightIntensity <= 0.5) uni_lightDim = false;
    if (uni_lightIntensity >= 1.0) uni_lightDim = true;
    uni_lightIntensity = 0.8 + 0.2 * sin(uni_leafMove);
    uni_leafMove += 0.05;

    glutPostRedisplay();
    glutTimerFunc(16, updateUniversity, 0);
}

// SCENE 4: CONVOCATION

static float conv_diplomaX = 0.05f;
static float conv_cloudOffset = 0.0f;
static float conv_cloudSpeed = 0.0005f;
static int conv_flag = 1;
static bool conv_showImages = true;
void conv_fcircle(float x, float y, float r) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 60; i++) {
        float a = 2.0f * PI * i / 60;
        glVertex2f(x + r * cos(a), y + r * sin(a));
    }
    glEnd();
}

void conv_fellipse(float x, float y, float rx, float ry) {
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= 60; i++) {
        float a = 2.0f * PI * i / 60;
        glVertex2f(x + rx * cos(a), y + ry * sin(a));
    }
    glEnd();
}

void conv_quad(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void conv_drawDome() {
    glColor3f(0.75f, 0.75f, 0.75f);
    conv_fcircle(0.0f, 0.35f, 0.25f);
    glColor3f(0.2f, 0.2f, 0.2f);
    glBegin(GL_LINES);
        glVertex2f(-0.21f, 0.47f); glVertex2f(0.21f, 0.47f);
        glVertex2f(-0.25f, 0.35f); glVertex2f(0.25f, 0.35f);
        glVertex2f(-0.21f, 0.23f); glVertex2f(0.21f, 0.23f);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    drawText(-0.11f, 0.40f, "CONVOCATION", GLUT_BITMAP_HELVETICA_12);
    drawText(-0.035f, 0.30f, "DAY", GLUT_BITMAP_HELVETICA_12);
    glColor3f(1.0f, 1.0f, 1.0f);
    conv_quad(-0.1f, 0.13f, 0.1f, 0.19f);
    glColor3f(0.0f, 0.0f, 0.0f);
    drawText(-0.08f, 0.15f, "ICONIC TONEB", GLUT_BITMAP_HELVETICA_10);
}

void conv_drawStageElements() {
    glColor3f(0.8f, 0.2f, 0.15f);
    conv_quad(-0.45f, -0.45f, 0.45f, -0.25f);
    glColor3f(0.4f, 0.2f, 0.1f);
    conv_quad(-0.04f, -0.25f, 0.04f, -0.1f);
    conv_quad(-0.05f, -0.1f, 0.05f, -0.08f);
    glColor3f(0.9f, 0.7f, 0.1f);
    conv_quad(0.15f, -0.25f, 0.35f, -0.15f);
    conv_fcircle(0.18f, -0.13f, 0.02f);
    conv_fcircle(0.25f, -0.13f, 0.02f);
    conv_fcircle(0.32f, -0.13f, 0.02f);
    glColor3f(0.8f, 0.4f, 0.2f);
    conv_quad(-0.25f, -0.25f, -0.2f, -0.2f);
    glColor3f(0.1f, 0.5f, 0.1f);
    conv_fcircle(-0.225f, -0.16f, 0.045f);
}

void conv_drawDetailedPerson(float x, bool isGirl, bool facingRight, float handOffset, bool animateEntireBody) {
    float direction = facingRight ? 1.0f : -1.0f;
    float currentOffset = animateEntireBody ? handOffset : 0.05f;
    float bodyShift = animateEntireBody ? (currentOffset - 0.05f) * direction : 0.0f;

    if (isGirl) {
        glColor3f(0.1f, 0.1f, 0.1f);
        conv_fellipse(x + bodyShift, -0.45f, 0.07f, 0.12f);
        conv_fcircle(x + bodyShift - 0.02f, -0.4f, 0.05f);
    }

    glColor3f(0.1f, 0.1f, 0.1f);
    conv_quad(x + bodyShift - 0.06f, -0.85f, x + bodyShift + 0.06f, -0.45f);
    conv_fellipse(x + bodyShift, -0.48f, 0.062f, 0.035f);

    glColor3f(1.0f, 0.8f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(x + bodyShift - 0.02f, -0.48f);
        glVertex2f(x + bodyShift - 0.02f, -0.85f);
        glVertex2f(x + bodyShift + 0.02f, -0.48f);
        glVertex2f(x + bodyShift + 0.02f, -0.85f);
    glEnd();

    glColor3f(1.0f, 0.85f, 0.7f);
    conv_quad(x + bodyShift - 0.015f, -0.48f, x + bodyShift + 0.015f, -0.44f);

    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(x + bodyShift + (0.04f * direction), -0.5f);
        glVertex2f(x + bodyShift + (0.05f * direction) + (0.07f * direction), -0.63f);
        glVertex2f(x + bodyShift + (0.05f * direction) + (0.05f * direction), -0.67f);
        glVertex2f(x + bodyShift + (0.02f * direction), -0.55f);
    glEnd();

    glColor3f(1.0f, 0.85f, 0.7f);
    conv_fellipse(x + bodyShift + (0.05f * direction) + (0.08f * direction), -0.65f, 0.02f, 0.015f);
    conv_fellipse(x + bodyShift + (0.02f * direction), -0.65f, 0.02f, 0.015f);

    glColor3f(0.1f, 0.1f, 0.1f);
    conv_quad(x + bodyShift - 0.035f, -0.92f, x + bodyShift - 0.015f, -0.85f);
    conv_quad(x + bodyShift + 0.015f, -0.92f, x + bodyShift + 0.035f, -0.85f);

    glColor3f(0.0f, 0.0f, 0.0f);
    conv_quad(x + bodyShift - 0.045f, -0.95f, x + bodyShift - 0.005f, -0.92f);
    conv_quad(x + bodyShift + 0.005f, -0.95f, x + bodyShift + 0.045f, -0.92f);

    glColor3f(1.0f, 0.85f, 0.7f);
    conv_fellipse(x + bodyShift, -0.4f, 0.045f, 0.055f);

    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(x + bodyShift, -0.32f);
        glVertex2f(x + bodyShift + 0.08f, -0.35f);
        glVertex2f(x + bodyShift, -0.38f);
        glVertex2f(x + bodyShift - 0.08f, -0.35f);
    glEnd();

    glColor3f(1.0f, 0.8f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(x + bodyShift + (0.07f * direction), -0.35f);
        glVertex2f(x + bodyShift + (0.08f * direction), -0.42f);
    glEnd();
}

void conv_update() {
    if (conv_flag) {
        conv_diplomaX -= 0.00003f;
        if (conv_diplomaX < -0.15f) conv_flag = 0;
    } else {
        conv_diplomaX += 0.00003f;
        if (conv_diplomaX > 0.05f) conv_flag = 1;
    }
    conv_cloudOffset += conv_cloudSpeed;
    if (conv_cloudSpeed > 0 && conv_cloudOffset > 2.0f)
        conv_cloudOffset = -2.0f;
    else if (conv_cloudSpeed < 0 && conv_cloudOffset < -2.0f)
        conv_cloudOffset = 2.0f;
}

void displayConvocation() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    glPushMatrix();

    // Sky
    glColor3f(0.6f, 0.85f, 1.0f);
    conv_quad(-1, -0.3, 1, 1);
    glColor3f(0.85f, 0.85f, 0.85f);
    conv_quad(-1, -1, 1, -0.3);

    // Moving clouds
    glPushMatrix();
    glTranslatef(conv_cloudOffset, 0.0f, 0.0f);
    glColor3f(1.0f, 1.0f, 1.0f);
    conv_fcircle(-0.8f, 0.85f, 0.06f);
    conv_fcircle(-0.85f, 0.82f, 0.05f);
    conv_fcircle(-0.75f, 0.82f, 0.05f);
    conv_fcircle(-0.35f, 0.75f, 0.05f);
    conv_fcircle(-0.4f, 0.72f, 0.04f);
    conv_fcircle(-0.3f, 0.72f, 0.04f);
    conv_fcircle(0.35f, 0.75f, 0.05f);
    conv_fcircle(0.3f, 0.72f, 0.04f);
    conv_fcircle(0.4f, 0.72f, 0.04f);
    conv_fcircle(0.8f, 0.85f, 0.06f);
    conv_fcircle(0.75f, 0.82f, 0.05f);
    conv_fcircle(0.85f, 0.82f, 0.05f);
    conv_fcircle(-2.8f, 0.85f, 0.06f);
    conv_fcircle(-2.85f, 0.82f, 0.05f);
    conv_fcircle(-2.75f, 0.82f, 0.05f);
    conv_fcircle(-2.35f, 0.75f, 0.05f);
    conv_fcircle(-2.4f, 0.72f, 0.04f);
    conv_fcircle(-2.3f, 0.72f, 0.04f);
    glPopMatrix();

    // Building pillars
    glColor3f(0.15f, 0.15f, 0.15f);
    conv_quad(-0.85f, -0.45f, -0.55f, 0.15f);
    conv_quad(0.55f, -0.45f, 0.85f, 0.15f);
    glColor3f(0.95f, 0.95f, 0.95f);
    conv_quad(-0.83f, -0.35f, -0.57f, 0.13f);
    conv_quad(0.57f, -0.35f, 0.83f, 0.13f);

    // Screen Images
    if (conv_showImages) {
        glColor3f(0.2f, 0.2f, 0.2f);
        conv_fellipse(-0.7f, -0.25f, 0.08f, 0.12f);
        glColor3f(1.0f, 0.85f, 0.7f);
        conv_fcircle(-0.7f, -0.05f, 0.055f);
        glColor3f(0.1f, 0.1f, 0.1f);
        conv_fellipse(-0.7f, 0.01f, 0.06f, 0.04f);
        glColor3f(0.2f, 0.2f, 0.2f);
        conv_fellipse(0.7f, -0.25f, 0.08f, 0.12f);
        glColor3f(1.0f, 0.85f, 0.7f);
        conv_fcircle(0.7f, -0.05f, 0.055f);
        glColor3f(0.1f, 0.1f, 0.1f);
        conv_fellipse(0.7f, 0.01f, 0.06f, 0.04f);
    }

    conv_drawDome();
    conv_drawStageElements();

    // Decorative elements
    glColor3f(0.15f, 0.35f, 0.75f);
    conv_quad(-0.4f, -0.25f, -0.38f, 0.1f);
    conv_quad(0.38f, -0.25f, 0.4f, 0.1f);
    conv_quad(-0.4f, 0.08f, 0.4f, 0.1f);

    glColor3f(1.0f, 0.85f, 0.1f);
    for (float x = -0.38f; x <= 0.38f; x += 0.045f)
        conv_fcircle(x, 0.08f, 0.025f);

    // Grass areas
    glColor3f(0.45f, 0.78f, 0.38f);
    conv_fellipse(-0.75f, -0.55f, 0.15f, 0.05f);
    conv_fellipse(0.75f, -0.55f, 0.15f, 0.05f);
    glColor3f(0.1f, 0.5f, 0.1f);
    conv_fcircle(-0.75f, -0.52f, 0.03f);
    conv_fcircle(-0.82f, -0.54f, 0.025f);
    conv_fcircle(-0.68f, -0.54f, 0.025f);
    conv_fcircle(0.75f, -0.52f, 0.03f);
    conv_fcircle(0.82f, -0.54f, 0.025f);
    conv_fcircle(0.68f, -0.54f, 0.025f);

    // Side triangles
    glBegin(GL_TRIANGLES);
    glColor3f(0.45f, 0.78f, 0.38f);
        glVertex2f(-1.0f, -0.6f);
        glVertex2f(-0.75f, -0.85f);
        glVertex2f(-1.0f, -1.0f);
        glVertex2f(1.0f, -0.6f);
        glVertex2f(0.75f, -0.85f);
        glVertex2f(1.0f, -1.0f);
    glEnd();

    // Bottom decorations
    glColor3f(0.8f, 0.4f, 0.2f);
    conv_quad(-0.95f, -0.98f, -0.85f, -0.88f);
    conv_quad(0.85f, -0.98f, 0.95f, -0.88f);

    glColor3f(0.15f, 0.55f, 0.15f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.93f, -0.75f);
        glVertex2f(-0.97f, -0.88f);
        glVertex2f(-0.89f, -0.88f);
        glVertex2f(-0.87f, -0.75f);
        glVertex2f(-0.91f, -0.88f);
        glVertex2f(-0.83f, -0.88f);
        glVertex2f(0.87f, -0.75f);
        glVertex2f(0.83f, -0.88f);
        glVertex2f(0.91f, -0.88f);
        glVertex2f(0.93f, -0.75f);
        glVertex2f(0.89f, -0.88f);
        glVertex2f(0.97f, -0.88f);
    glEnd();

    // People
    conv_drawDetailedPerson(-0.20f, true, true, 0.05f, false);
    conv_drawDetailedPerson(0.20f, false, false, 0.05f + (0.05f - conv_diplomaX), true);

    // Diploma
    glColor3f(1.0f, 1.0f, 1.0f);
    conv_quad(conv_diplomaX - 0.08f, -0.67f, conv_diplomaX + 0.08f, -0.63f);

    conv_update();

    glPopMatrix();
    glutSwapBuffers();
}

void updateConvocation() {

    conv_update();
}

// SCENE 5: CAREER
static float career_girlT = 0.0f;
static float career_doorGap = 0.000001f;
static float career_girlAlpha = 1.0f;
static float career_walkCycle = 0.0f;
static int career_animPhase = 0;
static bool career_isWalking = false;
static bool career_walkPaused = false;
// Replay function
void career_replay() {
    career_girlT = 0.0f;
    career_doorGap = 0.000001f;
    career_girlAlpha = 1.0f;
    career_walkCycle = 0.0f;
    career_animPhase = 0;
    career_isWalking = true;
    glutPostRedisplay();
}
float career_lerpf(float a, float b, float t) { return a + (b - a) * t; }
float career_girlScale() { return career_lerpf(1.0f, 0.55f, career_girlT); }
float career_girlFootY() { return career_lerpf(-0.95f, -0.535f, career_girlT); }
float career_girlFootX() { return 0.0f; }

void career_drawQuad(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
        glVertex2f(x1, y1); glVertex2f(x2, y1);
        glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void career_drawCircle(float cx, float cy, float rx, float ry, int segs = 60) {
    glBegin(GL_POLYGON);
        for (int i = 0; i < segs; i++) {
            float a = 2.0f * PI * i / segs;
            glVertex2f(cx + rx * cosf(a), cy + ry * sinf(a));
        }
    glEnd();
}

void career_drawBitmapString(float x, float y, void* font, const char* str) {
    glRasterPos2f(x, y);
    for (const char* c = str; *c; c++) glutBitmapCharacter(font, *c);
}

void career_drawBackground() {
    glColor3f(0.82f, 0.91f, 0.97f);
    career_drawQuad(-1, -1, 1, 1);
}

void career_drawGround() {
    glColor3f(0.58f, 0.78f, 0.36f);
    career_drawQuad(-1, -1, 1, -0.52f);
    glColor3f(0.55f, 0.55f, 0.55f);
    career_drawQuad(-0.32f, -0.60f, 0.32f, -0.52f);
    glColor3f(0.70f, 0.70f, 0.70f);
    career_drawQuad(-0.28f, -0.52f, 0.28f, -0.46f);
    glColor3f(0.80f, 0.80f, 0.80f);
    career_drawQuad(-0.30f, -1.0f, 0.30f, -0.52f);
    glColor3f(0.72f, 0.72f, 0.72f);
    career_drawQuad(-0.27f, -0.52f, 0.27f, -0.44f);
    glColor3f(0.55f, 0.55f, 0.55f);
    career_drawQuad(-0.62f, -0.62f, -0.30f, -0.52f);
    glColor3f(0.42f, 0.65f, 0.24f);
    career_drawQuad(-0.60f, -0.62f, -0.32f, -0.53f);
    glColor3f(0.46f, 0.68f, 0.28f);
    career_drawCircle(-0.52f, -0.57f, 0.055f, 0.040f);
    career_drawCircle(-0.42f, -0.56f, 0.050f, 0.038f);
    career_drawCircle(-0.34f, -0.57f, 0.040f, 0.034f);
    glColor3f(0.55f, 0.55f, 0.55f);
    career_drawQuad(0.30f, -0.62f, 0.62f, -0.52f);
    glColor3f(0.42f, 0.65f, 0.24f);
    career_drawQuad(0.32f, -0.62f, 0.60f, -0.53f);
    glColor3f(0.46f, 0.68f, 0.28f);
    career_drawCircle(0.38f, -0.57f, 0.040f, 0.034f);
    career_drawCircle(0.48f, -0.56f, 0.050f, 0.038f);
    career_drawCircle(0.56f, -0.57f, 0.045f, 0.036f);
}

void career_drawTree(float cx, float ground) {
    glColor3f(0.48f, 0.30f, 0.10f);
    career_drawQuad(cx - 0.025f, ground, cx + 0.025f, ground + 0.32f);
    glColor3f(0.28f, 0.52f, 0.14f);
    career_drawCircle(cx, ground + 0.35f, 0.175f, 0.160f);
    glColor3f(0.36f, 0.62f, 0.20f);
    career_drawCircle(cx, ground + 0.46f, 0.150f, 0.138f);
    glColor3f(0.44f, 0.70f, 0.26f);
    career_drawCircle(cx, ground + 0.56f, 0.122f, 0.115f);
    glColor3f(0.52f, 0.77f, 0.30f);
    career_drawCircle(cx, ground + 0.64f, 0.092f, 0.090f);
    glColor3f(0.58f, 0.82f, 0.34f);
    career_drawCircle(cx, ground + 0.71f, 0.062f, 0.062f);
}

void career_drawBuilding() {
    glColor3f(0.63f, 0.82f, 0.93f);
    career_drawQuad(-0.56f, -0.52f, 0.56f, 0.96f);
    glColor3f(0.92f, 0.93f, 0.95f);
    career_drawQuad(-0.60f, -0.52f, -0.50f, 0.96f);
    career_drawQuad(0.50f, -0.52f, 0.60f, 0.96f);
    glColor3f(0.80f, 0.82f, 0.85f);
    career_drawQuad(-0.50f, -0.52f, -0.485f, 0.96f);
    career_drawQuad(0.485f, -0.52f, 0.50f, 0.96f);
    glColor3f(0.50f, 0.70f, 0.83f);
    glLineWidth(3.0f);
    for (float y = -0.30f; y < 0.96f; y += 0.23f) {
        glBegin(GL_LINES); glVertex2f(-0.48f, y); glVertex2f(0.48f, y); glEnd();
    }
    for (float x = -0.48f; x < 0.50f; x += 0.23f) {
        glBegin(GL_LINES); glVertex2f(x, -0.50f); glVertex2f(x, 0.96f); glEnd();
    }
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1, 1, 1, 0.14f);
    glBegin(GL_QUADS);
        glVertex2f(0.15f, 0.08f); glVertex2f(0.24f, 0.08f);
        glVertex2f(0.52f, 0.82f); glVertex2f(0.43f, 0.82f);
    glEnd();
    glColor4f(1, 1, 1, 0.09f);
    glBegin(GL_QUADS);
        glVertex2f(0.30f, 0.08f); glVertex2f(0.35f, 0.08f);
        glVertex2f(0.56f, 0.52f); glVertex2f(0.51f, 0.52f);
    glEnd();
    glDisable(GL_BLEND);
    glColor3f(0.18f, 0.22f, 0.30f);
    career_drawQuad(-0.35f, 0.40f, 0.35f, 0.200f);
    glColor3f(0.93f, 0.94f, 0.95f);
    career_drawQuad(-0.28f, 0.38f, 0.28f, 0.10f);
    glColor3f(0.20f, 0.25f, 0.33f);
    career_drawQuad(-0.35f, -0.55f, 0.35f, 0.28f);
    glColor3f(0.26f, 0.32f, 0.42f);
    career_drawQuad(-0.29f, 0.1f, 0.29f, 0.23f);
    glColor3f(1.0f, 0.96f, 0.80f);
    career_drawCircle(-0.10f, 0.17f, 0.042f, 0.028f);
    career_drawCircle(0.10f, 0.17f, 0.042f, 0.028f);

    float dg = career_doorGap;
    glColor3f(0.60f, 0.80f, 0.92f);
    career_drawQuad(-0.29f, -0.52f, -0.20f, 0.13f);
    career_drawQuad(-0.195f, -0.52f, -0.003f, 0.13f);
    career_drawQuad(0.003f, -0.52f, 0.195f, 0.13f);
    career_drawQuad(0.20f, -0.52f, 0.29f, 0.13f);
    if (dg > 0.002f) {
        glColor3f(0.10f, 0.12f, 0.18f);
        career_drawQuad(-dg, -0.52f, dg, 0.13f);
    } else {
        glColor3f(0.20f, 0.25f, 0.33f);
        career_drawQuad(-0.00001f, -0.52f, 0.00001f, 0.13f);
    }
    glColor3f(0.3f, 0.4f, 0.5f);
    glLineWidth(3.0f);
    glBegin(GL_LINES); glVertex2f(-dg - 0.03f, -0.08f); glVertex2f(-dg - 0.03f, -0.20f); glEnd();
    glBegin(GL_LINES); glVertex2f(dg + 0.03f, -0.08f); glVertex2f(dg + 0.03f, -0.20f); glEnd();
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1, 1, 1, 0.17f);
    glBegin(GL_QUADS);
        glVertex2f(-0.27f, -0.50f); glVertex2f(-0.22f, -0.50f);
        glVertex2f(-0.17f, 0.11f);  glVertex2f(-0.22f, 0.11f);
    glEnd();
    glColor4f(1, 1, 1, 0.17f);
    glBegin(GL_QUADS);
        glVertex2f(0.04f, -0.50f); glVertex2f(0.09f, -0.50f);
        glVertex2f(0.09f, 0.11f);  glVertex2f(0.04f, 0.11f);
    glEnd();
    glDisable(GL_BLEND);
    glColor3f(0.92f, 0.93f, 0.95f);
    glLineWidth(25.0f);
    glBegin(GL_LINES);
        glVertex2f(-0.60f, 0.96f);
        glVertex2f(0.60f, 0.96f);
    glEnd();
}

void career_drawSignboard() {
    glColor3f(0.22f, 0.27f, 0.36f);
    career_drawQuad(0.635f, -0.70f, 0.665f, 0.10f);
    glColor3f(0.18f, 0.22f, 0.30f);
    career_drawQuad(0.60f, -0.34f, 0.93f, 0.10f);
    glColor3f(0.34f, 0.42f, 0.55f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(0.614f, -0.326f); glVertex2f(0.916f, -0.326f);
        glVertex2f(0.916f, 0.086f); glVertex2f(0.614f, 0.086f);
    glEnd();
    glColor3f(1, 1, 1);
    glLineWidth(3.0f);
    glBegin(GL_LINES); glVertex2f(0.90f, -0.22f); glVertex2f(0.64f, -0.22f); glEnd();
    glBegin(GL_TRIANGLES);
        glVertex2f(0.64f, -0.22f);
        glVertex2f(0.70f, -0.18f);
        glVertex2f(0.70f, -0.26f);
    glEnd();
}

void career_drawWoman() {
    if (career_girlAlpha <= 0.0f) return;

    float sc = career_girlScale();
    float fby = career_girlFootY();
    float fbx = career_girlFootX();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glPushMatrix();
    glTranslatef(fbx - (-0.20f) * sc, fby - (-0.90f) * sc, 0.0f);
    glScalef(sc, sc, 1.0f);

    float bx = -0.20f;
    float by = -0.90f;
    float swing = sinf(career_walkCycle) * 0.030f;
    float bs = swing;
    float fs = -swing;

    glColor4f(0.09f, 0.07f, 0.07f, career_girlAlpha);
    career_drawQuad(bx - 0.040f, by - 0.010f + bs, bx - 0.005f, by + 0.010f + bs);
    career_drawQuad(bx - 0.030f, by + 0.010f + bs, bx - 0.000f, by + 0.040f + bs);
    career_drawQuad(bx - 0.035f, by + 0.010f + bs, bx + 0.005f, by + 0.035f + bs);
    glColor4f(0.05f, 0.05f, 0.05f, career_girlAlpha);
    career_drawQuad(bx - 0.018f, by - 0.030f + bs, bx - 0.010f, by + 0.010f + bs);
    glColor4f(0.09f, 0.07f, 0.07f, career_girlAlpha);
    career_drawQuad(bx + 0.010f, by - 0.020f + fs, bx + 0.045f, by + 0.000f + fs);
    career_drawQuad(bx + 0.025f, by + 0.000f + fs, bx + 0.055f, by + 0.030f + fs);
    career_drawQuad(bx + 0.015f, by + 0.000f + fs, bx + 0.050f, by + 0.025f + fs);
    glColor4f(0.05f, 0.05f, 0.05f, career_girlAlpha);
    career_drawQuad(bx + 0.0458f, by - 0.035f + fs, bx + 0.053f, by + 0.000f + fs);

    glColor4f(0.11f, 0.11f, 0.15f, career_girlAlpha);
    glBegin(GL_QUADS);
        glVertex2f(bx - 0.035f, by + 0.030f + swing);
        glVertex2f(bx + 0.005f, by + 0.030f + swing);
        glVertex2f(bx + 0.005f, by + 0.255f + swing * 0.4f);
        glVertex2f(bx - 0.035f, by + 0.255f + swing * 0.4f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(bx + 0.015f, by + 0.028f - swing);
        glVertex2f(bx + 0.055f, by + 0.028f - swing);
        glVertex2f(bx + 0.055f, by + 0.255f - swing * 0.4f);
        glVertex2f(bx + 0.015f, by + 0.255f - swing * 0.4f);
    glEnd();

    glColor4f(0.96f, 0.96f, 0.96f, career_girlAlpha);
    career_drawQuad(bx - 0.054f, by + 0.240f, bx + 0.090f, by + 0.315f);
    career_drawQuad(bx - 0.053f, by + 0.305f, bx + 0.088f, by + 0.322f);
    career_drawQuad(bx - 0.052f, by + 0.318f, bx + 0.090f, by + 0.540f);

    glColor4f(0.96f, 0.96f, 0.96f, career_girlAlpha);
    glBegin(GL_QUADS);
        glVertex2f(bx - 0.056f, by + 0.460f); glVertex2f(bx - 0.020f, by + 0.460f);
        glVertex2f(bx - 0.026f, by + 0.365f); glVertex2f(bx - 0.062f, by + 0.365f);
    glEnd();
    glColor4f(0.93f, 0.77f, 0.63f, career_girlAlpha);
    glBegin(GL_QUADS);
        glVertex2f(bx - 0.060f, by + 0.370f); glVertex2f(bx - 0.028f, by + 0.370f);
        glVertex2f(bx - 0.022f, by + 0.318f); glVertex2f(bx - 0.058f, by + 0.318f);
    glEnd();
    glBegin(GL_POLYGON);
        glVertex2f(bx - 0.043f, by + 0.313f); glVertex2f(bx - 0.040f, by + 0.330f);
        glVertex2f(bx - 0.040f, by + 0.345f); glVertex2f(bx - 0.043f, by + 0.360f);
        glVertex2f(bx - 0.042f, by + 0.360f); glVertex2f(bx - 0.041f, by + 0.345f);
        glVertex2f(bx - 0.041f, by + 0.330f); glVertex2f(bx - 0.042f, by + 0.313f);
    glEnd();

    glColor4f(0.96f, 0.96f, 0.96f, career_girlAlpha);
    glBegin(GL_QUADS);
        glVertex2f(bx + 0.082f, by + 0.540f); glVertex2f(bx + 0.101f, by + 0.527f);
        glVertex2f(bx + 0.102f, by + 0.360f); glVertex2f(bx + 0.082f, by + 0.360f);
    glEnd();
    glColor4f(0.96f, 0.80f, 0.75f, career_girlAlpha);
    glBegin(GL_QUADS);
        glVertex2f(bx + 0.090f, by + 0.350f); glVertex2f(bx + 0.095f, by + 0.350f);
        glVertex2f(bx + 0.095f, by + 0.370f); glVertex2f(bx + 0.090f, by + 0.370f);
    glEnd();

    glColor4f(0.45f, 0.26f, 0.08f, career_girlAlpha);
    glLineWidth(4.0f);
    glBegin(GL_LINES);
        glVertex2f(bx - 0.020f, by + 0.540f); glVertex2f(bx + 0.040f, by + 0.450f);
        glVertex2f(bx + 0.040f, by + 0.450f); glVertex2f(bx + 0.100f, by + 0.360f);
    glEnd();
    glColor4f(0.60f, 0.35f, 0.12f, career_girlAlpha);
    career_drawQuad(bx + 0.080f, by + 0.300f, bx + 0.100f, by + 0.395f);
    glColor4f(0.72f, 0.45f, 0.18f, career_girlAlpha);
    glBegin(GL_LINES); glVertex2f(bx + 0.100f, by + 0.300f); glVertex2f(bx + 0.100f, by + 0.395f); glEnd();
    glColor4f(0.38f, 0.20f, 0.07f, career_girlAlpha);
    glBegin(GL_LINES); glVertex2f(bx + 0.080f, by + 0.300f); glVertex2f(bx + 0.080f, by + 0.395f); glEnd();
    glColor4f(0.50f, 0.28f, 0.10f, career_girlAlpha);
    career_drawQuad(bx + 0.078f, by + 0.395f, bx + 0.102f, by + 0.410f);
    glColor4f(0.70f, 0.42f, 0.16f, career_girlAlpha);
    glBegin(GL_LINES); glVertex2f(bx + 0.078f, by + 0.395f); glVertex2f(bx + 0.102f, by + 0.395f); glEnd();
    glColor4f(0.80f, 0.65f, 0.25f, career_girlAlpha);
    career_drawQuad(bx + 0.088f, by + 0.370f, bx + 0.095f, by + 0.382f);
    glColor4f(0.48f, 0.26f, 0.09f, career_girlAlpha);
    glLineWidth(1.2f);
    glBegin(GL_LINES); glVertex2f(bx + 0.090f, by + 0.305f); glVertex2f(bx + 0.090f, by + 0.390f); glEnd();

    glColor4f(0.93f, 0.77f, 0.63f, career_girlAlpha);
    career_drawQuad(bx + 0.006f, by + 0.536f, bx + 0.038f, by + 0.570f);

    glColor4f(0.93f, 0.77f, 0.63f, career_girlAlpha);
    glBegin(GL_POLYGON);
        for (int i = 0; i < 60; i++) {
            float a = 2.0f * PI * i / 60;
            glVertex2f((bx + 0.020f) + 0.058f * cosf(a), (by + 0.628f) + 0.068f * sinf(a));
        }
    glEnd();

    glColor4f(0.12f, 0.08f, 0.06f, career_girlAlpha);
    glBegin(GL_POLYGON);
        for (int i = 0; i < 60; i++) {
            float a = 2.0f * PI * i / 60;
            glVertex2f((bx + 0.020f) + 0.060f * cosf(a), (by + 0.638f) + 0.064f * sinf(a));
        }
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(bx - 0.048f, by + 0.440f); glVertex2f(bx - 0.005f, by + 0.440f);
        glVertex2f(bx + 0.000f, by + 0.695f); glVertex2f(bx - 0.056f, by + 0.695f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(bx - 0.030f, by + 0.558f); glVertex2f(bx - 0.005f, by + 0.558f);
        glVertex2f(bx - 0.005f, by + 0.690f); glVertex2f(bx - 0.030f, by + 0.630f);
    glEnd();
    glBegin(GL_QUADS);
        glVertex2f(bx + 0.040f, by + 0.570f); glVertex2f(bx + 0.055f, by + 0.570f);
        glVertex2f(bx + 0.055f, by + 0.648f); glVertex2f(bx + 0.040f, by + 0.648f);
    glEnd();

    glPopMatrix();
    glDisable(GL_BLEND);
}

void displayCareer() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    career_drawBackground();
    career_drawGround();
    career_drawTree(-0.82f, -0.52f);
    career_drawTree(0.80f, -0.52f);
    career_drawBuilding();
    career_drawSignboard();
    career_drawWoman();

    glColor3f(0.12f, 0.16f, 0.24f);
    career_drawBitmapString(-0.130f, 0.300f, GLUT_BITMAP_TIMES_ROMAN_24, "BIG COMPANY");
    glColor3f(1, 1, 1);
    career_drawBitmapString(0.623f, 0.038f, GLUT_BITMAP_HELVETICA_10, "WELCOME");
    career_drawBitmapString(0.640f, -0.020f, GLUT_BITMAP_HELVETICA_10, "TO");
    career_drawBitmapString(0.630f, -0.076f, GLUT_BITMAP_HELVETICA_10, "BIG COMPANY");

    // Status text
    if (career_isWalking) {
        glColor3f(0.25f, 0.45f, 0.25f);
        career_drawBitmapString(-0.20f, -0.85f, GLUT_BITMAP_HELVETICA_12, "DOWN to Pause | R to Replay | Right-click to Resume");
    } else {
        glColor3f(0.85f, 0.20f, 0.20f);
        career_drawBitmapString(-0.20f, -0.85f, GLUT_BITMAP_HELVETICA_12, "UP to Start | R to Replay | Right-click to Resume");
    }

    glutSwapBuffers();
}

void updateCareer(int value) {
    // Check if walking
    if (!career_isWalking) {
        glutPostRedisplay();
        glutTimerFunc(30, updateCareer, 0);
        return;
    }

    if (career_animPhase == 0) {
        career_girlT += 0.004f;
        career_walkCycle += 0.20f;
        if (career_girlT >= 1.0f) {
    career_girlT = 1.0f;
    career_animPhase = 1;
    playOnceSound("welcome.wav"); // door opens → welcome sound
}
    }
    else if (career_animPhase == 1) {
        career_doorGap += 0.005f;
        career_walkCycle += 0.04f;
        if (career_doorGap >= 0.12f) {
            career_doorGap = 0.12f;
            career_animPhase = 2;
        }
    }
    else if (career_animPhase == 2) {
        career_girlAlpha -= 0.022f;
        career_walkCycle += 0.20f;
        if (career_girlAlpha <= 0.0f) {
            career_girlAlpha = 0.0f;
            career_animPhase = 3;
        }
    }
    else if (career_animPhase == 3) {
        career_doorGap -= 0.003f;
        if (career_doorGap < 0.000001f) career_doorGap = 0.000001f;
        glutPostRedisplay();
        if (career_doorGap > 0.000001f)
            glutTimerFunc(30, updateCareer, 0);
        return;
    }
    glutPostRedisplay();
    glutTimerFunc(30, updateCareer, 0);
}

// MAIN DISPLAY ROUTER
//
void display() {
    switch (currentScene) {
        case SCENE_COVER: displayCover(); break;
        case SCENE_INSTRUCTION: drawInstructionPage(); break;
        case SCENE_SCHOOL: displaySchool(); break;
        case SCENE_COLLEGE: displayCollege(); break;
        case SCENE_UNIVERSITY: displayUniversity(); break;
        case SCENE_CONVOCATION: displayConvocation(); break;
        case SCENE_CAREER: displayCareer(); break;
        default: displayCover(); break;
    }
}


// GLOBAL TIMER - Updates current scene's animation

void updateTimer(int value) {
    switch (currentScene) {
        case SCENE_SCHOOL:
            updateSchool();
            break;
        case SCENE_COLLEGE:
            updateCollege();
            break;
        case SCENE_UNIVERSITY:
            for (int i = 0; i < 5; i++) {
                uni_cloudX[i] += uni_cloudSpeed;
                if (uni_cloudX[i] > 1.2f) uni_cloudX[i] = -1.5f;
            }
            break;
        case SCENE_CONVOCATION:
            updateConvocation();
            break;
        case SCENE_CAREER:

            break;
        default:
            break;
    }
    glutPostRedisplay();
    glutTimerFunc(30, updateTimer, 0);

}
// KEYBOARD NAVIGATION

void keyboardNav(unsigned char key, int x, int y) {
    // Direct scene jump with number keys
    switch (key) {
       case '1': currentScene = SCENE_COVER;       stopSound(); break;
case '2': currentScene = SCENE_INSTRUCTION; stopSound(); break;
case '3': currentScene = SCENE_SCHOOL;      playLoopSound("school.wav"); break;
case '4': currentScene = SCENE_COLLEGE;     playLoopSound("college.wav"); break;
case '5': currentScene = SCENE_UNIVERSITY;  playLoopSound("university.wav"); break;
case '6': currentScene = SCENE_CONVOCATION; playLoopSound("convocation.wav"); break;
case '7': currentScene = SCENE_CAREER;      playLoopSound("road.wav"); break;

       case 'n': case 'N':
    if (currentScene == SCENE_CAREER)
        currentScene = SCENE_COVER;
    else
        currentScene = (Scene)(currentScene + 1);
    if(currentScene == SCENE_SCHOOL)           playLoopSound("school.wav");
    else if(currentScene == SCENE_COLLEGE)     playLoopSound("college.wav");
    else if(currentScene == SCENE_UNIVERSITY)  playLoopSound("university.wav");
    else if(currentScene == SCENE_CONVOCATION) playLoopSound("convocation.wav");
    else if(currentScene == SCENE_CAREER)      playLoopSound("road.wav");
    else stopSound();
    break;
case 'b': case 'B':
    if (currentScene == SCENE_COVER)
        currentScene = SCENE_CAREER;
    else
        currentScene = (Scene)(currentScene - 1);
    if(currentScene == SCENE_SCHOOL)           playLoopSound("school.wav");
    else if(currentScene == SCENE_COLLEGE)     playLoopSound("college.wav");
    else if(currentScene == SCENE_UNIVERSITY)  playLoopSound("university.wav");
    else if(currentScene == SCENE_CONVOCATION) playLoopSound("convocation.wav");
    else if(currentScene == SCENE_CAREER)      playLoopSound("road.wav");
    else stopSound();
    break;
case 27:
    exit(0);
    break;
    }

    if (currentScene == SCENE_SCHOOL) {
        if (key == 'u') { school_girlMoving = true; school_girlStopped = false; }
        if (key == 'd') { school_girlMoving = false; school_girlStopped = true; }
    }

    if (currentScene == SCENE_UNIVERSITY) {
        if (key == 'o') {
            uni_windowLightOn = true;
            glutPostRedisplay();
        }
        if (key == 's') {
            uni_windowLightOn = false;
            glutPostRedisplay();
        }
    }

    if (currentScene == SCENE_CONVOCATION) {
        if (key == 'u') conv_cloudSpeed += 0.00005f;
        if (key == 'd') conv_cloudSpeed -= 0.00005f;
    }

    // CAREER SCENE CONTROLS
   if (currentScene == SCENE_CAREER) {
   if (key == 'r' || key == 'R') {
    career_girlT = 0.0f;
    career_doorGap = 0.000001f;
    career_girlAlpha = 1.0f;
    career_walkCycle = 0.0f;
    career_animPhase = 0;
    career_walkPaused = false;
    career_isWalking = true;
    playLoopSound("road.wav"); // restart road sound on replay
    glutPostRedisplay();
}
}
        }


void specialKeys(int key, int x, int y) {
    if (currentScene == SCENE_SCHOOL) {
        if (key == GLUT_KEY_UP || key == GLUT_KEY_RIGHT) {
            school_girlMoving = true;
            school_girlStopped = false;
        }
        if (key == GLUT_KEY_DOWN || key == GLUT_KEY_LEFT) {
            school_girlMoving = false;
            school_girlStopped = true;
        }
    }
    else if (currentScene == SCENE_COLLEGE) {
        if (key == GLUT_KEY_UP) college_animationRunning = true;
        if (key == GLUT_KEY_DOWN) college_animationRunning = false;
    }
    else if (currentScene == SCENE_CONVOCATION) {
        if (key == GLUT_KEY_UP) conv_cloudSpeed += 0.00005f;
        if (key == GLUT_KEY_DOWN) conv_cloudSpeed -= 0.00005f;
        if (key == GLUT_KEY_LEFT) if (conv_cloudSpeed > 0) conv_cloudSpeed = -conv_cloudSpeed;
        if (key == GLUT_KEY_RIGHT) if (conv_cloudSpeed < 0) conv_cloudSpeed = -conv_cloudSpeed;
    }
    else if (currentScene == SCENE_CAREER) {
        if (key == GLUT_KEY_UP) {
            career_isWalking = true;
        }
        if (key == GLUT_KEY_DOWN) {
            career_isWalking = false;
        }
    }
    glutPostRedisplay();
}
void mouseNav(int button, int state, int x, int y) {
    if (state != GLUT_DOWN) return;

    if (currentScene == SCENE_SCHOOL) {
        if (button == GLUT_RIGHT_BUTTON) { school_girlMoving = true; school_girlStopped = false; }
        if (button == GLUT_LEFT_BUTTON) { school_girlMoving = false; school_girlStopped = true; }
    }
    else if (currentScene == SCENE_COLLEGE) {
        if (button == GLUT_LEFT_BUTTON) college_animationRunning = true;
        if (button == GLUT_RIGHT_BUTTON) college_animationRunning = false;
    }
    else if (currentScene == SCENE_UNIVERSITY) {
        if (button == GLUT_LEFT_BUTTON) uni_lampOn = true;
        if (button == GLUT_RIGHT_BUTTON) uni_lampOn = false;
    }
  else if (currentScene == SCENE_CONVOCATION) {
    if (button == GLUT_LEFT_BUTTON) conv_showImages = false;
    if (button == GLUT_RIGHT_BUTTON) conv_showImages = true;
}
   else if (currentScene == SCENE_CAREER) {
    if (button == GLUT_RIGHT_BUTTON) {
        career_isWalking = true;
    }
}

    glutPostRedisplay();
}


void initGL() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1, 1, -1, 1);
    glMatrixMode(GL_MODELVIEW);
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(900, 600);

    glutInitWindowPosition(100, 20);
    glutCreateWindow("Pathway to Success: Education-to-Career Journey");

    initGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboardNav);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouseNav);
    glutTimerFunc(30, updateTimer, 0);
     glutTimerFunc(30, updateCareer, 0);
    glutMainLoop();
    return 0;
}

