/* londo_hw3.c
 * Fixed & Modernized Version
 */

#define _USE_MATH_DEFINES
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GL/glut.h>
#include <time.h>
#include <string.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

float WINDOW_SIZE = 700;
char* debug = "debug";
int totalNum = 10;          // total number of circles (10 by default)
float radius = 0.1;         // circle radius
int waitTime = 16;          // milliseconds between steps (~60fps)

// coordinates
float x[10];
float y[10];
// velocity
float vx[10];
float vy[10];
// color
float colorR[10];
float colorG[10];
float colorB[10];

float glowAlph[10];

int lights = 1;
float lightGlow = 0;

// Function to write a string to the screen at a specified location
void bitmapText(float x, float y, const char* words) {
    glRasterPos2f(x, y);
    int len = (int) strlen(words);
    for(int i = 0; i < len; i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, words[i]);
    }
}

// Creates a gl triangle fan circle of indicated radius and segments
void flatCircle(float cx, float cy, float radius, int segments) {
    float phi, x1, y1;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);                 // center vertex
    for (int j = 0; j <= segments; j++) {
        phi = 2.0f * M_PI * j / segments;
        x1 = radius * cos(phi) + cx;
        y1 = radius * sin(phi) + cy;
        glVertex2f(x1, y1);
    }
    glEnd();
}

void circle(float cx, float cy,
            float outerR, float outerG, float outerB,
            float radius, int segments)
{
    float phi, x1, y1;
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(outerR + 0.3f, outerG + 0.3f, outerB + 0.3f); // inner color
    glVertex2f(cx, cy);                                    // center vertex
    glColor3f(outerR, outerG, outerB);                     // outer color
    for (int j = 0; j <= segments; j++) {
        phi = 2.0f * M_PI * j / segments;
        x1 = radius * cos(phi) + cx;
        y1 = radius * sin(phi) + cy;
        glVertex2f(x1, y1);
    }
    glEnd();
}

void circleOutline(float cx, float cy,
            float outerR, float outerG, float outerB,
            float radius, int segments)
{
    float phi, x1, y1;
    glBegin(GL_LINES);
    glColor3f(outerR + 0.3f, outerG + 0.3f, outerB + 0.3f);
    for (int j = 0; j <= segments; j++) {
        phi = 2.0f * M_PI * j / segments;
        x1 = radius * cos(phi) + cx;
        y1 = radius * sin(phi) + cy;
        glVertex2f(x1, y1);
        phi = 2.0f * M_PI * (j + 1) / segments;
        x1 = radius * cos(phi) + cx;
        y1 = radius * sin(phi) + cy;
        glVertex2f(x1, y1);
    }
    glEnd();
}

void glow(float cx, float cy,
            float outerR, float outerG, float outerB, float outerA,
            float radius, int segments)
{
    float phi, x1, y1;
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(outerR + 0.5f, outerG + 0.5f, outerB + 0.5f, outerA); // inner
    glVertex2f(cx, cy);
    glColor4f(outerR, outerG, outerB, 0.0f);                      // outer
    for (int j = 0; j <= segments; j++) {
        phi = 2.0f * M_PI * j / segments;
        x1 = radius * cos(phi) + cx;
        y1 = radius * sin(phi) + cy;
        glVertex2f(x1, y1);
    }
    glEnd();
}

// Initializes all circle positions, colors, and velocities
void initCircles(void) {
    srand(time(NULL));
    for(int i = 0; i < totalNum; i++) {
        x[i] = ((rand() % (int)(200 - (radius * 200))) / 100.0f) - (1.0f - radius);
        y[i] = ((rand() % (int)(200 - (radius * 200))) / 100.0f) - (1.0f - radius);
        
        colorR[i] = (rand() % 10) / 10.0f;
        colorG[i] = (rand() % 10) / 10.0f;
        colorB[i] = (rand() % 10) / 10.0f;

        vx[i] = ((rand() % 200) / 10000.0f) - 0.01f;
        vy[i] = ((rand() % 200) / 10000.0f) - 0.01f;

        glowAlph[i] = 0.0f;
    }
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    if(lights) {
        // 3 background color panels
        glBegin(GL_POLYGON);
        glColor3f(0.42f, 1.0f, 0.87f);
        glVertex2f(-1.0f, -1.0f);
        glVertex2f(-1.0f, 1.0f);
        glColor3f(0.14f, 0.62f, 0.76f);
        glVertex2f((-1.0f / 3.0f), 1.0f);
        glVertex2f((-1.0f / 3.0f), -1.0f);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(0.69f, 0.29f, 0.74f);
        glVertex2f((-1.0f / 3.0f), -1.0f);
        glVertex2f((-1.0f / 3.0f), 1.0f);
        glColor3f(0.92f, 0.33f, 0.38f);
        glVertex2f((1.0f / 3.0f), 1.0f);
        glVertex2f((1.0f / 3.0f), -1.0f);
        glEnd();

        glBegin(GL_POLYGON);
        glColor3f(0.99f, 0.54f, 0.41f);
        glVertex2f((1.0f / 3.0f), -1.0f);
        glVertex2f((1.0f / 3.0f), 1.0f);
        glColor3f(1.0f, 0.82f, 0.53f);
        glVertex2f(1.0f, 1.0f);
        glVertex2f(1.0f, -1.0f);
        glEnd();

        // Help text
        glColor3f(0.92f / 3.0f, 0.33f / 3.0f, 0.38f / 3.0f);
        bitmapText(-0.45f, 0.85f, "press <spacebar> to turn out the light!");

        // Shadows
        for (int i = 0; i < totalNum; i++) {
            glColor4f(0.0f, 0.0f, 0.0f, 0.5f);
            flatCircle(x[i] + x[i] / 15.0f, y[i] + (y[i] - 1.0f) / 20.0f, radius, 30);
        }

        // Ball body & dynamic glow
        for (int i = 0; i < totalNum; i++) {
            float gAlph = glowAlph[i] - 0.3f;
            circle(x[i], y[i], colorR[i] + gAlph, colorG[i] + gAlph, colorB[i] + gAlph, radius, 30);
            if(glowAlph[i] > 0.0f) {
                glowAlph[i] -= 0.02f;
                glow(x[i], y[i], colorR[i] + glowAlph[i], colorG[i] + glowAlph[i], colorB[i] + glowAlph[i], glowAlph[i], radius + 0.1f, 30);
            }
        }

        // Desk light
        glow(0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.8f + lightGlow, 1.0f, 30);
        if(lightGlow > 0.0f) {
            lightGlow -= 0.04f;
        }

    } else {
        // Lights out mode - corner lights
        glow(-1.0f,  1.0f, -0.08f, 0.50f, 0.37f, 0.3f + lightGlow, 0.2f, 30);
        glow( 1.0f,  1.0f,  0.50f, 0.32f, 0.03f, 0.3f + lightGlow, 0.2f, 30);
        glow( 1.0f, -1.0f,  0.50f, 0.32f, 0.03f, 0.3f + lightGlow, 0.2f, 30);
        glow(-1.0f, -1.0f, -0.08f, 0.50f, 0.37f, 0.3f + lightGlow, 0.2f, 30);

        // Help text
        glColor4f(0.38f, 0.92f, 0.38f, 0.1f + lightGlow);
        bitmapText(-0.45f, 0.85f, "press <spacebar> to turn on the light!");
        if(lightGlow > 0.0f) {
            lightGlow -= 0.04f;
        }

        // Outlines & collision glow
        for (int i = 0; i < totalNum; i++) {
            glow(x[i], y[i], colorR[i], colorG[i], colorB[i], 1.0f, radius + 0.04f, 30);
            glColor3f(0.0f, 0.0f, 0.0f);
            flatCircle(x[i], y[i], radius, 30);
            circleOutline(x[i], y[i], colorR[i] + glowAlph[i], colorG[i] + glowAlph[i], colorB[i] + glowAlph[i], radius, 30);
        }

        for (int i = 0; i < totalNum; i++) {
            if(glowAlph[i] > 0.0f) {
                glowAlph[i] -= 0.02f;
                glow(x[i], y[i], colorR[i] + glowAlph[i], colorG[i] + glowAlph[i], colorB[i] + glowAlph[i], glowAlph[i], radius + 0.1f, 30);
            }
        }
    }

    glFlush();
}

void timer(int value) {
    for(int i = 0; i < totalNum; i++) {
        x[i] += vx[i];
        y[i] += vy[i];
    }

    // Edge boundary bounces
    for(int i = 0; i < totalNum; i++) {
        if(x[i] > 1.0f - radius) {
            x[i] = 1.0f - radius;
            vx[i] = -vx[i];
            lightGlow = 1.0f;
        } else if(x[i] < -1.0f + radius) {
            x[i] = -1.0f + radius;
            vx[i] = -vx[i];
            lightGlow = 1.0f;
        }

        if(y[i] > 1.0f - radius) {
            y[i] = 1.0f - radius;
            vy[i] = -vy[i];
            lightGlow = 1.0f;
        } else if(y[i] < -1.0f + radius) {
            y[i] = -1.0f + radius;
            vy[i] = -vy[i];
            lightGlow = 1.0f;
        }

        // Circle-to-circle 2D collision resolution
        for(int j = i + 1; j < totalNum; j++) {
            float dx = x[i] - x[j];
            float dy = y[i] - y[j];
            float dSq = dx * dx + dy * dy;

            if (dSq <= 4.0f * radius * radius) {
                float dvx = vx[j] - vx[i];
                float dvy = vy[j] - vy[i];
                float dP = dx * dvx + dy * dvy;

                if (dP > 0.0f) {
                    float factor = dP / dSq;
                    float xChange = dx * factor;
                    float yChange = dy * factor;

                    vx[i] += xChange;
                    vy[i] += yChange;
                    vx[j] -= xChange;
                    vy[j] -= yChange;

                    glowAlph[i] = 0.8f;
                    glowAlph[j] = 0.8f;
                }
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(waitTime, timer, 1);
}

void mouse(int butt, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if(butt == GLUT_LEFT_BUTTON) {
            for(int i = 0; i < totalNum; i++) {
                vx[i] /= 2.0f;
                vy[i] /= 2.0f;
            }
            glutPostRedisplay();
        } else if (butt == GLUT_RIGHT_BUTTON) {
            for(int i = 0; i < totalNum; i++) {
                vx[i] *= 2.0f;
                vy[i] *= 2.0f;
            }
            glutPostRedisplay();
        }
    }
}

// Correct signature: unsigned char key
void keyboard(unsigned char key, int x, int y) {
    if (key == 27) {         // ESC key
        exit(0);
    } else if (key == ' ') {  // Spacebar key
        lights = !lights;
    }
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspectRatio = (float)h / (float)w;

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    if (h >= w)
        gluOrtho2D(-1.0, 1.0, -aspectRatio, aspectRatio);
    else
        gluOrtho2D(-1.0 / aspectRatio, 1.0 / aspectRatio, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);

    glViewport(0, 0, w, h);
}

int main(int argc, char **argv) {
    initCircles();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA | GLUT_ALPHA);

    glutInitWindowPosition(0, 0);
    glutInitWindowSize(WINDOW_SIZE, WINDOW_SIZE);
    glutCreateWindow("circles!!!");
    glClearColor(0.0f, 0.0f, 0.0f, 0.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glutDisplayFunc(display);
    glutTimerFunc(waitTime, timer, 1);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}