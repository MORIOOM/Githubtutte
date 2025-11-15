#include <windows.h>
#include <GL/glut.h>
#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <string>

int FPS = 50;
int start = 0;
int gv = 0;
int score = 0;

float roadDivTop = 0;
float roadDivMdl = 0;
float roadDivBtm = 0;

int lrIndex = 0;
float car1 = 0;
int lrIndex1 = 0;
float car2 = 35;
int lrIndex2 = 0;
float car3 = 70;
int lrIndex3 = 0;

const int font1 = (int)GLUT_BITMAP_TIMES_ROMAN_24;
const int font2 = (int)GLUT_BITMAP_HELVETICA_18;
const int font3 = (int)GLUT_BITMAP_8_BY_13;

void renderBitmapString(float x, float y, void *font, const char *string)
{
    const char *c;
    glRasterPos2f(x, y);
    for (c = string; *c != '\0'; c++)
        glutBitmapCharacter(font, *c);
}

void startGame()
{
    // Road
    glColor3f(0.412f, 0.412f, 0.412f);
    glBegin(GL_POLYGON);
    glVertex2f(20, 0);
    glVertex2f(20, 100);
    glVertex2f(80, 100);
    glVertex2f(80, 0);
    glEnd();

    // Road sides
    glColor3f(1, 1, 1);
    glBegin(GL_POLYGON);
    glVertex2f(20, 0);
    glVertex2f(20, 100);
    glVertex2f(23, 100);
    glVertex2f(23, 0);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(77, 0);
    glVertex2f(77, 100);
    glVertex2f(80, 100);
    glVertex2f(80, 0);
    glEnd();

    // Road dividers
    glColor3f(1, 1, 0);
    glBegin(GL_POLYGON);
    glVertex2f(48, roadDivTop + 80);
    glVertex2f(48, roadDivTop + 100);
    glVertex2f(52, roadDivTop + 100);
    glVertex2f(52, roadDivTop + 80);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(48, roadDivMdl + 40);
    glVertex2f(48, roadDivMdl + 60);
    glVertex2f(52, roadDivMdl + 60);
    glVertex2f(52, roadDivMdl + 40);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(48, roadDivBtm);
    glVertex2f(48, roadDivBtm + 20);
    glVertex2f(52, roadDivBtm + 20);
    glVertex2f(52, roadDivBtm);

    glEnd();

    if (start == 1)
    {
        // Move dividers only when game running
        roadDivTop -= 0.5f;
        if (roadDivTop < -100) roadDivTop = 20;

        roadDivMdl -= 0.5f;
        if (roadDivMdl < -60) roadDivMdl = 60;

        roadDivBtm -= 0.5f;
        if (roadDivBtm < -20) roadDivBtm = 100;
    }

    // Player car
    glColor3f(0, 0, 0);
    glBegin(GL_POLYGON);
    glVertex2f(lrIndex + 24, 5);
    glVertex2f(lrIndex + 24, 7);
    glVertex2f(lrIndex + 32, 7);
    glVertex2f(lrIndex + 32, 5);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(lrIndex + 24, 1);
    glVertex2f(lrIndex + 24, 3);
    glVertex2f(lrIndex + 32, 3);
    glVertex2f(lrIndex + 32, 1);
    glEnd();

    glColor3f(1, 1, 0.5);
    glBegin(GL_POLYGON);
    glVertex2f(lrIndex + 26, 1);
    glVertex2f(lrIndex + 26, 8);
    glColor3f(1, 1, 0.5);
    glVertex2f(lrIndex + 28, 10);
    glVertex2f(lrIndex + 30, 8);
    glVertex2f(lrIndex + 30, 1);
    glEnd();

    // Enemy cars
    int cars[] = { (int)car1, (int)car2, (int)car3 };
    int *lr[] = { &lrIndex1, &lrIndex2, &lrIndex3 };
    float colors[3][3] = { {1, 0, 0}, {0, 1, 0}, {0, 0, 1} };

    for (int i = 0; i < 3; i++)
    {
        // Wheels
        glColor3f(0, 0, 0);
        glBegin(GL_POLYGON);
        glVertex2f(*lr[i] + 24, cars[i] + 96);
        glVertex2f(*lr[i] + 24, cars[i] + 94);
        glVertex2f(*lr[i] + 32, cars[i] + 94);
        glVertex2f(*lr[i] + 32, cars[i] + 96);
        glEnd();

        glBegin(GL_POLYGON);
        glVertex2f(*lr[i] + 24, cars[i] + 100);
        glVertex2f(*lr[i] + 24, cars[i] + 98);
        glVertex2f(*lr[i] + 32, cars[i] + 98);
        glVertex2f(*lr[i] + 32, cars[i] + 100);
        glEnd();

        // Body
        glColor3f(colors[i][0], colors[i][1], colors[i][2]);
        glBegin(GL_POLYGON);
        glVertex2f(*lr[i] + 26, cars[i] + 100);
        glVertex2f(*lr[i] + 26, cars[i] + 93);
        glVertex2f(*lr[i] + 28, cars[i] + 91);
        glVertex2f(*lr[i] + 30, cars[i] + 93);
        glVertex2f(*lr[i] + 30, cars[i] + 100);
        glEnd();

        if (start == 1 && gv == 0)
        {
            cars[i]--;
            if (cars[i] < -100)
            {
                cars[i] = 0;
                *lr[i] = lrIndex;
                score++;
            }
            if ((abs(lrIndex - *lr[i]) < 8) && (cars[i] + 100 < 10))
            {
                start = 0;
                gv = 1;
            }
        }
    }

    car1 = (float)cars[0];
    car2 = (float)cars[1];
    car3 = (float)cars[2];

    char buffer[50];
    sprintf(buffer, "SCORE: %d", score);
    glColor3f(0, 1, 0);
    renderBitmapString(80.5f, 95.0f, (void*)font3, buffer);

    // (Info)
    glColor3f(0, 1, 1);
    renderBitmapString(80.5f, 91.0f, (void*)font3, "MORIOM KHATUN");
    renderBitmapString(80.5f, 88.0f, (void*)font3, "Date:15-11-2025");

    // (Instructions to start)
    if (start == 0 && gv == 0)
    {
        glColor3f(1, 0, 0);
        renderBitmapString(30.0f, 70.0f, (void*)font1, "2D Car Racing Game");

        glColor3f(0, 1, 0);
        renderBitmapString(30.0f, 65.0f, (void*)font2, "Press SPACE to Start");
        renderBitmapString(30.0f, 62.0f, (void*)font2, "Press ESC   to Exit");

        glColor3f(1, 1, 1);
        renderBitmapString(30.0f, 38.0f, (void*)font3, "Press RIGHT to Turn Right");
        renderBitmapString(30.0f, 35.0f, (void*)font3, "Press LEFT  to Turn Left");

        renderBitmapString(30.0f, 32.0f, (void*)font3, "Press UP to Increase Speed");
        renderBitmapString(30.0f, 29.0f, (void*)font3, "Press DOWN  to Decrease Speed");
    }

    // Game over screen
    if (gv == 1)
    {
        glColor3f(1, 0, 0);
        renderBitmapString(35.0f, 70.0f, (void*)font1, "GAME OVER");
        char buffer2[50];
        sprintf(buffer2, "Your Score is : %d", score);
        renderBitmapString(33.0f, 66.0f, (void*)font1, buffer2);
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glClearColor(0.184f, 0.310f, 0.310f, 1.0f);

    // Always draw road and objects
    startGame();

    glFlush();
    glutSwapBuffers();
}

void spe_key(int key, int x, int y)
{
    if (key == GLUT_KEY_DOWN && FPS > 10) FPS -= 2;
    if (key == GLUT_KEY_UP) FPS += 2;
    if (key == GLUT_KEY_LEFT)
    {
        lrIndex -= FPS / 10;
        if (lrIndex < 0) lrIndex = 0;
    }
    if (key == GLUT_KEY_RIGHT)
    {
        lrIndex += FPS / 10;
        if (lrIndex > 44) lrIndex = 44;
    }
}

void processKeys(unsigned char key, int x, int y)
{
    if (key == ' ')
    {
        if (start == 0 && gv == 0)
        {
            // Start new game
            start = 1;
            gv = 0;
            FPS = 50;
            roadDivTop = roadDivMdl = roadDivBtm = 0;
            lrIndex = car1 = lrIndex1 = lrIndex2 = lrIndex3 = 0;
            car2 = 35;
            car3 = 70;
            score = 0;
        }
        else if (start == 0 && gv == 1)
        {
            // Restart after game over
            start = 1;
            gv = 0;
            FPS = 50;
            roadDivTop = roadDivMdl = roadDivBtm = 0;
            lrIndex = car1 = lrIndex1 = lrIndex2 = lrIndex3 = 0;
            car2 = 35;
            car3 = 70;
            score = 0;
        }
    }
    if (key == 27) exit(0); // ESC to exit
}

void timer(int)
{
    glutPostRedisplay();
    glutTimerFunc(1000 / FPS, timer, 0);
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowSize(500, 650);
    glutInitWindowPosition(400, 20);
    glutCreateWindow("2D-Car-Game by MORIOM KHATUN");

    glutDisplayFunc(display);
    glutSpecialFunc(spe_key);
    glutKeyboardFunc(processKeys);

    glOrtho(0, 100, 0, 100, -1, 1);
    glClearColor(0.184f, 0.310f, 0.310f, 1.0f);

    glutTimerFunc(1000, timer, 0);
    glutMainLoop();
    return 0;
}
