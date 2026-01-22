#include <windows.h>
#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <string>
#include <stdlib.h>
#include <ctime>// Add this for std::string if needed

// ===== FUNCTION DECLARATIONS =====
void drawCircleMidpoint(float cx, float cy, float r);
void drawLineDDA(float x1, float y1, float x2, float y2);
void drawWindmill();

// ================= AIRPLANE =================
bool planeOn = false;
bool showPlane = true;
float planeX = 0.003f;
float planeY = 0.65f;
float planeSpeed = 0.002f;
bool isRaining = false;

const int RAIN_COUNT = 200;
float rainX[RAIN_COUNT];
float rainY[RAIN_COUNT];
float windmillAngle = 0.0f;

bool snowIsFalling = false;
const int howManySnow =140 ;
float snowX[140];
float snowY[140];
bool isThunder = false;
int thunderTimer = 0;
float humanX = -1.2f; // FOR HUMAN WITH UMBRELLA
bool rainMode = false; // FOR HUMAN WITH UMBRELLA
bool umbrellaOn = false; // FOR HUMAN WITH UMBRELLA


float car1X = -0.8f;  // Red car - bottom lane
float car2X = 0.3f;   // Blue car - top lane
float boat1X = -1.0f;
float boat2X = 0.5f;
float cloud1X = -0.75f;
float cloud2X = -0.05f;
float cloud3X = 0.55f;
float bird1X = 0.30f; // Bird 1 position
float bird2X = 0.48f; // Bird 2 position
float bird3X = 0.62f; // Bird 3 position

// Control variables
bool isNightMode = false;
bool animationPaused = false;
float car1Speed = 0.01f;
float car2Speed = -0.012f;

void drawThunder() {
    if (!isThunder) return;

    glColor3f(1.0f, 1.0f, 0.0f);
    glLineWidth(3.0f);

    glBegin(GL_LINE_STRIP);

        glVertex2f(cloud1X + 0.1f, 0.78f);
        glVertex2f(cloud1X + 0.05f, 0.5f);
        glVertex2f(cloud1X + 0.15f, 0.3f);
        glVertex2f(cloud1X + 0.0f, 0.0f);
        glVertex2f(cloud1X + 0.1f, -0.3f);
    glEnd();

    glLineWidth(1.0f);
}

void makeSnow() {
    srand(time(NULL));   // Make it different every time you run
    for(int i = 0; i < howManySnow; i++) {
        snowX[i] = -1.0f + (rand() % 2000) / 1000.0f;    // Random X between -1.0 and +1.0
        snowY[i] = 0.6f + (rand() % 1400) / 1000.0f;     // Random Y starting from 0.6 to 2.0
    }
}

// ----------------- Make Snow -----------------
// This function creates snow in simple way, without random numbers
/*void makeSnow() {
    for(int i = 0; i < howManySnow; i++) {
        snowX[i] = -1.0 + i * 0.015;  // spread snow evenly from left to right
        snowY[i] = 1.0 + i * 0.005;   // start snow a little above screen
    }
}/*/
void snowDraw() {
    if(!snowIsFalling) return;

    glColor3f(1,1,1);
    glPointSize(2.8);

    glBegin(GL_POINTS);
    for(int i = 0; i < howManySnow; i++) {
        glVertex2f(snowX[i], snowY[i]);
    }
    glEnd();
}
// ----------------- Move Snow -----------------
// This function makes snow fall from top to bottom
void snowMove() {
    if(!snowIsFalling) return;  // if snow is off, do nothing

    for(int i = 0; i < howManySnow; i++) {
        snowY[i] -= 0.007;       // move snow down slowly



        // if snow goes below the screen
        if(snowY[i] < -1.1) {
            snowY[i] = 1.3;      // reset to top
            // keep X same as before, no random needed
        }
    }
}



void initRain()
{
    for (int i = 0; i < RAIN_COUNT; i++)
    {
        rainX[i] = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
        rainY[i] = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
    }
}
void drawRain()
{
    if (!isRaining) return;

    glColor3f(0.7f, 0.7f, 1.0f); // light blue rain
    glLineWidth(1.0f);

    glBegin(GL_LINES);
    for (int i = 0; i < RAIN_COUNT; i++)
    {
        glVertex2f(rainX[i], rainY[i]);
        glVertex2f(rainX[i], rainY[i] - 0.05f);
    }
    glEnd();
}

// FOR CLOUDS
void drawCircle(float cx, float cy, float r)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 100; i++)
    {
        float angle = 2.0f * 3.1416f * i / 100;
        glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
    }
    glEnd();
}
/*
//SRS
void drawAirplane()
{
    if (!planeOn) return;

    glPushMatrix();
    glTranslatef(planeX, planeY, 0.0f);

    // ================= BODY =================
    glColor3f(0.85f, 0.85f, 0.9f);
    glBegin(GL_QUADS);
        glVertex2f(-0.08f, -0.02f);
        glVertex2f( 0.10f, -0.02f);
        glVertex2f( 0.10f,  0.02f);
        glVertex2f(-0.08f,  0.02f);
    glEnd();

    // ================= NOSE (3D EFFECT) =================
    glColor3f(0.7f, 0.7f, 0.8f);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.10f, -0.02f);
        glVertex2f(0.14f,  0.00f);
        glVertex2f(0.10f,  0.02f);
    glEnd();

    // ================= WINGS =================
    glColor3f(0.75f, 0.75f, 0.85f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.02f,  0.00f);
        glVertex2f(-0.18f,  0.06f);
        glVertex2f(-0.05f,  0.00f);
    glEnd();

    glBegin(GL_TRIANGLES);
        glVertex2f(-0.02f,  0.00f);
        glVertex2f(-0.18f, -0.06f);
        glVertex2f(-0.05f,  0.00f);
    glEnd();

    // ================= TAIL =================
    glColor3f(0.6f, 0.6f, 0.7f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.08f,  0.02f);
        glVertex2f(-0.12f,  0.06f);
        glVertex2f(-0.10f,  0.02f);
    glEnd();

    glPopMatrix();
}
*/
void drawRiver()
{
    // River water - different colors for day/night
    if(isNightMode) {
        glColor3f(0.1f, 0.2f, 0.4f);  // Dark blue for night
    } else {
        glColor3f(0.2f, 0.4f, 0.8f);  // Bright blue for day
    }

    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.95f);
        glVertex2f(1.0f, -0.95f);
        glVertex2f(1.0f, -1.0f);
        glVertex2f(-1.0f, -1.0f);
    glEnd();

    // River wave lines
    if(isNightMode) {
        glColor3f(0.2f, 0.3f, 0.6f);  // Darker for night
    } else {
        glColor3f(0.3f, 0.5f, 0.9f);  // Lighter for day
    }

    glLineWidth(1.0f);
    glBegin(GL_LINES);
    for(float x = -1.0f; x <= 1.0f; x += 0.2f)
    {
        glVertex2f(x, -0.96f);
        glVertex2f(x + 0.1f, -0.98f);
    }
    glEnd();
}

void drawBoats()
{
    // Boat 1
    glColor3f(0.8f, 0.6f, 0.2f); // Boat body
    glBegin(GL_QUADS);
        glVertex2f(boat1X - 0.15f, -0.97f);
        glVertex2f(boat1X + 0.15f, -0.97f);
        glVertex2f(boat1X + 0.1f, -0.93f);
        glVertex2f(boat1X - 0.1f, -0.93f);
    glEnd();

    glColor3f(0.5f, 0.3f, 0.1f); // Boat stripe
    glBegin(GL_QUADS);
        glVertex2f(boat1X - 0.12f, -0.95f);
        glVertex2f(boat1X + 0.12f, -0.95f);
        glVertex2f(boat1X + 0.12f, -0.94f);
        glVertex2f(boat1X - 0.12f, -0.94f);
    glEnd();

    glColor3f(0.3f, 0.2f, 0.1f); // Mast
    glBegin(GL_QUADS);
        glVertex2f(boat1X - 0.01f, -0.93f);
        glVertex2f(boat1X + 0.01f, -0.93f);
        glVertex2f(boat1X + 0.01f, -0.87f);
        glVertex2f(boat1X - 0.01f, -0.87f);
    glEnd();

    glColor3f(0.9f, 0.9f, 0.7f); // Sail
    glBegin(GL_TRIANGLES);
        glVertex2f(boat1X, -0.87f);
        glVertex2f(boat1X - 0.1f, -0.90f);
        glVertex2f(boat1X, -0.93f);
    glEnd();

    // Boat 2
    glColor3f(0.6f, 0.2f, 0.2f); // Boat body
    glBegin(GL_QUADS);
        glVertex2f(boat2X - 0.12f, -0.97f);
        glVertex2f(boat2X + 0.12f, -0.97f);
        glVertex2f(boat2X + 0.08f, -0.94f);
        glVertex2f(boat2X - 0.08f, -0.94f);
    glEnd();

    glColor3f(0.9f, 0.9f, 0.9f); // Cabin
    glBegin(GL_QUADS);
        glVertex2f(boat2X - 0.05f, -0.94f);
        glVertex2f(boat2X + 0.05f, -0.94f);
        glVertex2f(boat2X + 0.05f, -0.90f);
        glVertex2f(boat2X - 0.05f, -0.90f);
    glEnd();

    // Cabin windows - light on at night
    if(isNightMode) {
        glColor3f(1.0f, 0.9f, 0.5f); // Yellow light for night
    } else {
        glColor3f(0.1f, 0.1f, 0.1f); // Dark for day
    }

    glBegin(GL_QUADS);
        glVertex2f(boat2X - 0.03f, -0.92f);
        glVertex2f(boat2X - 0.01f, -0.92f);
        glVertex2f(boat2X - 0.01f, -0.91f);
        glVertex2f(boat2X - 0.03f, -0.91f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(boat2X + 0.01f, -0.92f);
        glVertex2f(boat2X + 0.03f, -0.92f);
        glVertex2f(boat2X + 0.03f, -0.91f);
        glVertex2f(boat2X + 0.01f, -0.91f);
    glEnd();
}

void drawBank()
{
    // River bank (sand/grass area)
    if(isNightMode) {
        glColor3f(0.6f, 0.5f, 0.3f); // Darker sand for night
    } else {
        glColor3f(0.8f, 0.7f, 0.5f); // Sandy color for day
    }

    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.9f);
        glVertex2f(1.0f, -0.9f);
        glVertex2f(1.0f, -0.95f);
        glVertex2f(-1.0f, -0.95f);
    glEnd();

    // Some bushes/plants on the bank
    if(isNightMode) {
        glColor3f(0.1f, 0.3f, 0.1f); // Dark green for night
    } else {
        glColor3f(0.3f, 0.6f, 0.2f); // Bright green for day
    }

    drawCircle(-0.8f, -0.91f, 0.03f);
    drawCircle(-0.4f, -0.91f, 0.02f);
    drawCircle(0.0f, -0.91f, 0.025f);
    drawCircle(0.4f, -0.91f, 0.03f);
    drawCircle(0.8f, -0.91f, 0.02f);
}

void drawMovingCar1()
{
    // Car 1 (Red) - BOTTOM LANE
    // Car body
    glColor3f(0.85f, 0.15f, 0.15f);
    glBegin(GL_QUADS);
        glVertex2f(car1X - 0.1f, -0.74f);
        glVertex2f(car1X + 0.1f, -0.74f);
        glVertex2f(car1X + 0.1f, -0.68f);
        glVertex2f(car1X - 0.1f, -0.68f);
    glEnd();

    // Car top
    glColor3f(0.95f, 0.75f, 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(car1X - 0.06f, -0.68f);
        glVertex2f(car1X + 0.02f, -0.68f);
        glVertex2f(car1X + 0.0f, -0.64f);
        glVertex2f(car1X - 0.04f, -0.64f);
    glEnd();

    // Wheels
    glColor3f(0,0,0);
    glBegin(GL_QUADS);
        glVertex2f(car1X - 0.08f, -0.74f);
        glVertex2f(car1X - 0.04f, -0.74f);
        glVertex2f(car1X - 0.04f, -0.77f);
        glVertex2f(car1X - 0.08f, -0.77f);

        glVertex2f(car1X + 0.04f, -0.74f);
        glVertex2f(car1X + 0.08f, -0.74f);
        glVertex2f(car1X + 0.08f, -0.77f);
        glVertex2f(car1X + 0.04f, -0.77f);
    glEnd();
}

void drawMovingCar2()
{
    // Car 2 (Blue) - TOP LANE
    // Car body
    glColor3f(0.20f, 0.30f, 0.80f);
    glBegin(GL_QUADS);
        glVertex2f(car2X - 0.09f, -0.66f);
        glVertex2f(car2X + 0.09f, -0.66f);
        glVertex2f(car2X + 0.09f, -0.60f);
        glVertex2f(car2X - 0.09f, -0.60f);
    glEnd();

    // Car top
    glColor3f(0.70f, 0.80f, 1.0f);
    glBegin(GL_QUADS);
        glVertex2f(car2X - 0.07f, -0.60f);
        glVertex2f(car2X + 0.03f, -0.60f);
        glVertex2f(car2X + 0.01f, -0.56f);
        glVertex2f(car2X - 0.05f, -0.56f);
    glEnd();

    // Wheels
    glColor3f(0,0,0);
    glBegin(GL_QUADS);
        glVertex2f(car2X - 0.07f, -0.66f);
        glVertex2f(car2X - 0.03f, -0.66f);
        glVertex2f(car2X - 0.03f, -0.69f);
        glVertex2f(car2X - 0.07f, -0.69f);

        glVertex2f(car2X + 0.03f, -0.66f);
        glVertex2f(car2X + 0.07f, -0.66f);
        glVertex2f(car2X + 0.07f, -0.69f);
        glVertex2f(car2X + 0.03f, -0.69f);
    glEnd();
}

void drawMoon()
{
    // Draw moon for night mode
    glColor3f(0.95f, 0.95f, 0.8f);
    drawCircle(0.8f, 0.8f, 0.08f);

    // Moon craters
    glColor3f(0.85f, 0.85f, 0.7f);
    drawCircle(0.78f, 0.82f, 0.015f);
    drawCircle(0.83f, 0.78f, 0.02f);
    drawCircle(0.76f, 0.76f, 0.012f);
}

void drawSun()
{
    // Draw sun for day mode
    glColor3f(1.0f, 1.0f, 0.0f);
    drawCircle(0.8f, 0.8f, 0.08f);

    // Sun rays
    glColor3f(1.0f, 0.9f, 0.0f);
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    for(int i = 0; i < 12; i++) {
        float angle = 2.0f * 3.1416f * i / 12;
        glVertex2f(0.8f + 0.1f * cos(angle), 0.8f + 0.1f * sin(angle));
        glVertex2f(0.8f + 0.15f * cos(angle), 0.8f + 0.15f * sin(angle));
    }
    glEnd();
    glLineWidth(1.0f);
}

void drawBirds()
{
    // Draw flying birds - only visible during day
    if(!isNightMode) {
        glColor3f(0.0f, 0.0f, 0.0f);
        glLineWidth(4.0f);

        // Bird 1
        glBegin(GL_LINES);
        glVertex2f(bird1X, 0.75f);
        glVertex2f(bird1X + 0.03f, 0.78f);
        glVertex2f(bird1X + 0.03f, 0.78f);
        glVertex2f(bird1X + 0.06f, 0.76f);
        glVertex2f(bird1X + 0.06f, 0.76f);
        glVertex2f(bird1X + 0.09f, 0.78f);
        glVertex2f(bird1X + 0.09f, 0.78f);
        glVertex2f(bird1X + 0.12f, 0.75f);
        glEnd();

        // Bird 2
        glBegin(GL_LINES);
        glVertex2f(bird2X, 0.72f);
        glVertex2f(bird2X + 0.03f, 0.75f);
        glVertex2f(bird2X + 0.03f, 0.75f);
        glVertex2f(bird2X + 0.06f, 0.73f);
        glVertex2f(bird2X + 0.06f, 0.73f);
        glVertex2f(bird2X + 0.09f, 0.75f);
        glVertex2f(bird2X + 0.09f, 0.75f);
        glVertex2f(bird2X + 0.12f, 0.72f);
        glEnd();

        // Bird 3
        glBegin(GL_LINES);
        glVertex2f(bird3X, 0.78f);
        glVertex2f(bird3X + 0.03f, 0.81f);
        glVertex2f(bird3X + 0.03f, 0.81f);
        glVertex2f(bird3X + 0.06f, 0.79f);
        glVertex2f(bird3X + 0.06f, 0.79f);
        glVertex2f(bird3X + 0.09f, 0.81f);
        glVertex2f(bird3X + 0.09f, 0.81f);
        glVertex2f(bird3X + 0.12f, 0.78f);
        glEnd();

        glLineWidth(2.0f);
    }
}

//srs
void update()
{
    windmillAngle += 0.5f;

    if (windmillAngle >= 360.0f)
        windmillAngle = 0.0f;

    glutPostRedisplay();
}


void walkHuman(int)
{
    humanX += 0.004f;

    if (humanX > 1.2f)
        humanX = -1.2f;

    glutPostRedisplay();
    glutTimerFunc(30, walkHuman, 0);
}

/* void keyboard(unsigned char key, int, int)
{
    if (key == 'r' || key == 'R')
        rainMode = !rainMode;

    if ((key == 'u' || key == 'U') && rainMode)
        umbrellaOn = !umbrellaOn;

    glutPostRedisplay();
}
*/
void update(int value)
{
    if(!animationPaused) {
        // Move cars
        car1X += car1Speed;
        if(car1X > 1.2f) car1X = -1.2f;
        if(car1X < -1.2f) car1X = 1.2f;

        car2X += car2Speed;
        if(car2X > 1.2f) car2X = -1.2f;
        if(car2X < -1.2f) car2X = 1.2f;

        // Move boats
        boat1X += 0.005f;
        if(boat1X > 1.2f) boat1X = -1.2f;

        boat2X += 0.003f;
        if(boat2X > 1.2f) boat2X = -1.2f;

        // Move clouds slowly
        cloud1X += 0.0005f;
        cloud2X += 0.0007f;
        cloud3X += 0.0004f;

        if(cloud1X > 1.3f) cloud1X = -1.3f;
        if(cloud2X > 1.3f) cloud2X = -1.3f;
        if(cloud3X > 1.3f) cloud3X = -1.3f;

        // Move birds (only during day)
        if(!isNightMode) {
            bird1X += 0.003f;  // Birds fly slower than clouds
            bird2X += 0.0025f;
            bird3X += 0.0035f;

            // Reset birds when they fly off screen
            if(bird1X > 1.5f) bird1X = -0.5f;
            if(bird2X > 1.5f) bird2X = -0.5f;
            if(bird3X > 1.5f) bird3X = -0.5f;
        }

        if (isRaining)
        {
            for (int i = 0; i < RAIN_COUNT; i++)
            {
                rainY[i] -= 0.035f; // smoother speed
                if (rainY[i] < -1.0f)
                {
                    rainY[i] = 1.0f;
                    rainX[i] = ((float)rand() / RAND_MAX) * 2.0f - 1.0f;
                }
            }
        }
        snowMove();
        if (isThunder) {
        thunderTimer--;
        if (thunderTimer <= 0) {
            isThunder = false; // টাইমার শেষ হলে বজ্রপাত বন্ধ হয়ে যাবে
        }
    }

    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); // ~60 FPS
}


//srs
void drawAirplane()
{
    if (!planeOn) return;

    glPushMatrix();
    glTranslatef(planeX, planeY, 0.0f);

    // ================= BODY (3D illusion) =================
    glColor3f(0.85f, 0.85f, 0.85f);
    glBegin(GL_QUADS);
        glVertex2f(-0.12f, -0.02f);
        glVertex2f( 0.12f, -0.02f);
        glVertex2f( 0.14f,  0.02f);
        glVertex2f(-0.14f,  0.02f);
    glEnd();

    // ================= TOP BODY (DEPTH) =================
    glColor3f(0.95f, 0.95f, 0.95f);
    glBegin(GL_QUADS);
        glVertex2f(-0.10f, 0.02f);
        glVertex2f( 0.10f, 0.02f);
        glVertex2f( 0.08f, 0.05f);
        glVertex2f(-0.08f, 0.05f);
    glEnd();

    // ================= WINGS =================
    glColor3f(0.75f, 0.75f, 0.75f);
    glBegin(GL_QUADS);
        glVertex2f(-0.02f, -0.02f);
        glVertex2f( 0.02f, -0.02f);
        glVertex2f( 0.18f, -0.08f);
        glVertex2f(-0.18f, -0.08f);
    glEnd();

    // ================= TAIL =================
    glColor3f(0.7f, 0.7f, 0.7f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.12f, 0.02f);
        glVertex2f(-0.08f, 0.10f);
        glVertex2f(-0.04f, 0.02f);
    glEnd();

    // ================= WINDOWS =================
    glColor3f(0.2f, 0.4f, 0.8f);
    for (int i = 0; i < 3; i++)
    {
        glBegin(GL_QUADS);
            glVertex2f(-0.02f + i*0.04f, 0.01f);
            glVertex2f( 0.01f + i*0.04f, 0.01f);
            glVertex2f( 0.01f + i*0.04f, 0.03f);
            glVertex2f(-0.02f + i*0.04f, 0.03f);
        glEnd();
    }

    glPopMatrix();
}


void drawPlane()
{
    if (!planeOn) return;

    float y = 0.65f;   // sky height

    // === BODY ===
    glColor3f(0.8f, 0.8f, 0.85f);
    glBegin(GL_QUADS);
        glVertex2f(planeX - 0.08f, y);
        glVertex2f(planeX + 0.08f, y);
        glVertex2f(planeX + 0.06f, y - 0.03f);
        glVertex2f(planeX - 0.06f, y - 0.03f);
    glEnd();

    // === COCKPIT (3D feel) ===
    glColor3f(0.3f, 0.3f, 0.5f);
    glBegin(GL_QUADS);
        glVertex2f(planeX + 0.02f, y);
        glVertex2f(planeX + 0.06f, y);
        glVertex2f(planeX + 0.05f, y - 0.02f);
        glVertex2f(planeX + 0.02f, y - 0.02f);
    glEnd();

    // === WINGS ===
    glColor3f(0.6f, 0.6f, 0.7f);
    glBegin(GL_TRIANGLES);
        glVertex2f(planeX, y - 0.015f);
        glVertex2f(planeX - 0.12f, y - 0.06f);
        glVertex2f(planeX + 0.12f, y - 0.06f);
    glEnd();

    // === TAIL ===
    glBegin(GL_TRIANGLES);
        glVertex2f(planeX - 0.06f, y);
        glVertex2f(planeX - 0.09f, y + 0.04f);
        glVertex2f(planeX - 0.04f, y);
    glEnd();
}

void updatePlane(int value)
{
    if (planeOn)
    {
        //planeX += 0.01f;
        planeX += planeSpeed;

        if (planeX > 1.4f)
            planeX = -1.4f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, updatePlane, 0);
}



// Keyboard function
void keyboard(unsigned char key, int x, int y)
{
    switch(key) {
        case 'd': // Day mode
        case 'D':
            isNightMode = false;
            break;

        case 'n': // Night mode
        case 'N':
            isNightMode = true;
            break;

        case ' ': // Space bar to pause/resume animation
            animationPaused = !animationPaused;
            break;
          case 'w':
            snowIsFalling= true;
            break;
        case 'W':
          snowIsFalling = false;
            break;
            case 't':
case 'T':
    isThunder = true;
    thunderTimer = 10;
    break;
    case 'p':
    isThunder = false;
    break;


       case 'r': // start rain
        case 'R':
            if (key == 'r') {
                isRaining = true;
            }
            else { // 'R' - reset
                car1X = -0.8f;
                car2X = 0.3f;
                bird1X = 0.30f;
                bird2X = 0.48f;
                bird3X = 0.62f;
            }
            break;
        case 's': // stop rain
        case 'S':
            isRaining = false;
            break;

        case '1': // Increase red car speed
            car1Speed += 0.002f;
            break;

        case '2': // Decrease red car speed
            car1Speed -= 0.002f;
            break;

        case '3': // Increase blue car speed
            car2Speed += 0.002f;
            break;

        case '4': // Decrease blue car speed
            car2Speed -= 0.002f;
            break;

        case '5': // Reverse red car direction
            car1Speed = -car1Speed;
            break;

        case '6': // Reverse blue car direction
            car2Speed = -car2Speed;
            break;

        case 'b': // Speed up birds
        case 'B':
            bird1X += 0.1f; // Jump forward
            break;

      //--------------------------------
//srs
/*case 'u':
case 'U':
    if (isRaining) {
        umbrellaOn = !umbrellaOn;
    }
    break;
*/

case 'u':
case 'U':
    if (isRaining)
        umbrellaOn = !umbrellaOn;
    break;
// -------- AIRPLANE TOGGLE --------

case 'm':
case 'M':
    planeOn = !planeOn;
    break;
case '+':
    planeSpeed += 0.0005f;
    break;

case '-':
    planeSpeed -= 0.0005f;
    if (planeSpeed < 0.0002f) planeSpeed = 0.0002f;
    break;


//------------------------------------------
        case 27: // ESC key to exit
            exit(0);
            break;
    }

    glutPostRedisplay();
}

// Special keyboard function for arrow keys
void specialKeys(int key, int x, int y)
{
    switch(key) {
        case GLUT_KEY_UP: // Speed up all animation
            car1Speed *= 1.1f;
            car2Speed *= 1.1f;
            break;

        case GLUT_KEY_DOWN: // Slow down all animation
            car1Speed *= 0.9f;
            car2Speed *= 0.9f;
            break;

        case GLUT_KEY_LEFT: // Move red car left manually
            car1X -= 0.05f;
            break;

        case GLUT_KEY_RIGHT: // Move red car right manually
            car1X += 0.05f;
            break;

        case GLUT_KEY_F1: // Reset all positions
            car1X = -0.8f;
            car2X = 0.3f;
            bird1X = 0.30f;
            bird2X = 0.48f;
            bird3X = 0.62f;
            car1Speed = 0.01f;
            car2Speed = -0.012f;
            break;
    }

    glutPostRedisplay();
}

/*
void drawLineDDA(float x1, float y1, float x2, float y2)
{
    int steps = 100;
    float dx = (x2 - x1) / steps;
    float dy = (y2 - y1) / steps;

    float x = x1, y = y1;
    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++)
    {
        glVertex2f(x, y);
        x += dx;
        y += dy;
    }
    glEnd();
}
*/

void drawLineDDA(float x1, float y1, float x2, float y2)
{
    float dx = x2 - x1;
    float dy = y2 - y1;

    float steps = fabs(dx) > fabs(dy) ? fabs(dx) : fabs(dy);

    float xInc = dx / steps;
    float yInc = dy / steps;

    float x = x1;
    float y = y1;

    glBegin(GL_POINTS);
    for (int i = 0; i <= steps; i++)
    {
        glVertex2f(x, y);
        x += xInc;
        y += yInc;
    }
    glEnd();
}

void drawMidpointCircle(float cx, float cy, float r)
{
    glBegin(GL_POINTS);
    for (int i = 0; i <= 360; i++)
    {
        float rad = i * 3.1416f / 180.0f;
        glVertex2f(cx + r * cos(rad), cy + r * sin(rad));
    }
    glEnd();
}


void drawWindmill()
{
    float cx = 0.65f;   // X position (near mountain)
    float cy = -0.10f;  // Y position
    float bladeLen = 0.12f;

    // Tower
    glColor3f(0.4f, 0.4f, 0.4f);
    glBegin(GL_QUADS);
        glVertex2f(cx - 0.015f, -0.80f);
        glVertex2f(cx + 0.015f, -0.80f);
        glVertex2f(cx + 0.010f, cy);
        glVertex2f(cx - 0.010f, cy);
    glEnd();

    // Hub (Midpoint Circle)
    glColor3f(0.9f, 0.9f, 0.9f);
    drawCircleMidpoint(cx, cy, 0.02f);

    // Blades (DDA)
    glColor3f(0.8f, 0.8f, 0.8f);

    for (int i = 0; i < 4; i++)
    {
        float angle = windmillAngle + i * 90.0f;
        float rad = angle * 3.1416f / 180.0f;

        float x2 = cx + bladeLen * cos(rad);
        float y2 = cy + bladeLen * sin(rad);

        drawLineDDA(cx, cy, x2, y2);
    }
}
void updateWindmill(int value)
{
    windmillAngle += 2.0f;
    if (windmillAngle > 360.0f)
        windmillAngle -= 360.0f;

    glutPostRedisplay();
    glutTimerFunc(16, updateWindmill, 0);
}

/*
void drawCircleMidpoint(float cx, float cy, float r)
{
    glBegin(GL_POINTS);
    for (int i = 0; i <= 360; i++)
    {
        float rad = i * 3.1416f / 180.0f;
        glVertex2f(cx + r * cos(rad), cy + r * sin(rad));
    }
    glEnd();
}
*/

void drawCircleMidpoint(float cx, float cy, float r)
{
    float x = 0;
    float y = r;
    float d = 1 - r;

    glBegin(GL_POINTS);
    while (x <= y)
    {
        glVertex2f(cx + x, cy + y);
        glVertex2f(cx - x, cy + y);
        glVertex2f(cx + x, cy - y);
        glVertex2f(cx - x, cy - y);
        glVertex2f(cx + y, cy + x);
        glVertex2f(cx - y, cy + x);
        glVertex2f(cx + y, cy - x);
        glVertex2f(cx - y, cy - x);

        if (d < 0)
            d += 2 * x + 3;
        else
        {
            d += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
    glEnd();
}

void display()
{
    // Set background color based on day/night mode
    if(isNightMode) {
        glClearColor(0.05f, 0.05f, 0.15f, 1.0f); // Dark blue for night
    } else {
        glClearColor(1.0f, 1.0f, 1.0f, 1.0f); // White for day
    }

    glClear(GL_COLOR_BUFFER_BIT);

    // Sky - different colors for day/night
    if(isNightMode) {
        glColor3f(0.1f, 0.1f, 0.3f); // Dark blue for night
    } else {
        glColor3f(0.6f, 0.85f, 1.0f); // Light blue for day
    }

    glBegin(GL_QUADS);
        glVertex2f(-1.0f,  1.0f);
        glVertex2f( 1.0f,  1.0f);
        glVertex2f( 1.0f, -0.6f);
        glVertex2f(-1.0f, -0.6f);
    glEnd();

    // Draw sun or moon
    if(isNightMode) {
        drawMoon();
    } else {
        drawSun();
    }

    // BACK MOUNTAINS - darker at night
    if(isNightMode) {
        glColor3f(0.25f, 0.35f, 0.30f); // Dark green for night
    } else {
        glColor3f(0.45f, 0.60f, 0.50f); // Light green for day
    }

    glBegin(GL_TRIANGLES);
        glVertex2f(-1.3f, -0.55f);
        glVertex2f(-0.9f,  0.45f);
        glVertex2f(-0.5f, -0.55f);

        glVertex2f(-0.9f, -0.55f);
        glVertex2f(-0.4f,  0.50f);
        glVertex2f( 0.1f, -0.55f);

        glVertex2f(-0.4f, -0.55f);
        glVertex2f( 0.2f,  0.55f);
        glVertex2f( 0.8f, -0.55f);

        glVertex2f( 0.2f, -0.55f);
        glVertex2f( 0.7f,  0.48f);
        glVertex2f( 1.3f, -0.55f);
    glEnd();

    // FRONT MOUNTAINS - darker at night
    if(isNightMode) {
        glColor3f(0.10f, 0.20f, 0.15f); // Very dark green for night
    } else {
        glColor3f(0.20f, 0.38f, 0.26f); // Medium green for day
    }

    glBegin(GL_TRIANGLES);
        glVertex2f(-1.3f, -0.65f);
        glVertex2f(-0.8f,  0.25f);
        glVertex2f(-0.3f, -0.65f);

        glVertex2f(-0.8f, -0.65f);
        glVertex2f(-0.2f,  0.30f);
        glVertex2f( 0.3f, -0.65f);

        glVertex2f(-0.2f, -0.65f);
        glVertex2f( 0.4f,  0.35f);
        glVertex2f( 0.9f, -0.65f);

        glVertex2f( 0.4f, -0.65f);
        glVertex2f( 0.9f,  0.28f);
        glVertex2f( 1.4f, -0.65f);
    glEnd();

    //SRS
    // ================= WINDMILL =================
float wmX = 0.55f;
float wmY = -0.10f;

// tower
glColor3f(0.6f, 0.6f, 0.6f);
glBegin(GL_QUADS);
    glVertex2f(wmX - 0.01f, wmY - 0.30f);
    glVertex2f(wmX + 0.01f, wmY - 0.30f);
    glVertex2f(wmX + 0.005f, wmY);
    glVertex2f(wmX - 0.005f, wmY);
glEnd();

// hub (MIDPOINT)
glColor3f(0.2f, 0.2f, 0.2f);
drawCircleMidpoint(wmX, wmY, 0.015f);

// blades (DDA + rotation)
glPushMatrix();
glTranslatef(wmX, wmY, 0);
glRotatef(windmillAngle, 0, 0, 1);
glTranslatef(-wmX, -wmY, 0);

glColor3f(1.0f, 1.0f, 1.0f);
drawLineDDA(wmX, wmY, wmX, wmY + 0.15f);
drawLineDDA(wmX, wmY, wmX + 0.13f, wmY - 0.07f);
drawLineDDA(wmX, wmY, wmX - 0.13f, wmY - 0.07f);

glPopMatrix();


    // CLOUDS - gray at night, white during day
    if(isNightMode) {
        glColor3f(0.4f, 0.4f, 0.5f); // Gray for night
    } else {
        glColor3f(0.95f, 0.95f, 0.95f); // White for day
    }

    drawCircle(cloud1X, 0.78f, 0.08f);
    drawCircle(cloud1X + 0.07f, 0.82f, 0.10f);
    drawCircle(cloud1X + 0.17f, 0.78f, 0.08f);

    drawCircle(cloud2X, 0.75f, 0.09f);
    drawCircle(cloud2X + 0.08f, 0.79f, 0.11f);
    drawCircle(cloud2X + 0.18f, 0.75f, 0.09f);

    drawCircle(cloud3X, 0.80f, 0.08f);
    drawCircle(cloud3X + 0.08f, 0.84f, 0.10f);
    drawCircle(cloud3X + 0.17f, 0.80f, 0.08f);



    //srs
    if (planeOn)
{
    glPushMatrix();
    glTranslatef(planeX, planeY, 0);

    // Body
    glColor3f(0.85f, 0.85f, 0.9f);
    glBegin(GL_QUADS);
        glVertex2f(-0.10f,  0.02f);
        glVertex2f( 0.10f,  0.02f);
        glVertex2f( 0.08f, -0.02f);
        glVertex2f(-0.08f, -0.02f);
    glEnd();

    // Nose
    glColor3f(0.9f, 0.9f, 0.95f);
    glBegin(GL_TRIANGLES);
        glVertex2f(0.10f,  0.02f);
        glVertex2f(0.15f,  0.00f);
        glVertex2f(0.10f, -0.02f);
    glEnd();

    // Wing
    glColor3f(0.7f, 0.7f, 0.8f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.02f, 0.00f);
        glVertex2f(-0.18f, 0.08f);
        glVertex2f(-0.12f, 0.00f);
    glEnd();

    // Tail
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.10f, 0.02f);
        glVertex2f(-0.14f, 0.06f);
        glVertex2f(-0.12f, 0.02f);
    glEnd();

    glPopMatrix();
}

    // Draw flying birds
    drawBirds();
drawWindmill(); // for windmill


    // Buildings - different colors for night
    // Building 1
    if(isNightMode) {
        glColor3f(0.4f, 0.4f, 0.4f); // Dark gray for night
    } else {
        glColor3f(0.6f, 0.6f, 0.6f); // Light gray for day
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.95f, -0.6f);
        glVertex2f(-0.80f, -0.6f);
        glVertex2f(-0.80f,  0.3f);
        glVertex2f(-0.95f,  0.3f);
    glEnd();

    // Building windows - some lit at night
    if(isNightMode) {
        // Randomly lit windows for night
        glColor3f(1.0f, 1.0f, 0.8f); // Yellow light
    } else {
        glColor3f(0.2f, 0.4f, 0.8f); // Blue for day
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.90f,  0.2f);
        glVertex2f(-0.85f,  0.2f);
        glVertex2f(-0.85f,  0.0f);
        glVertex2f(-0.90f,  0.0f);

        glVertex2f(-0.90f, -0.2f);
        glVertex2f(-0.85f, -0.2f);
        glVertex2f(-0.85f, -0.4f);
        glVertex2f(-0.90f, -0.4f);
    glEnd();

    // Building 2
    if(isNightMode) {
        glColor3f(0.6f, 0.5f, 0.3f); // Dark beige for night
    } else {
        glColor3f(0.8f, 0.7f, 0.5f); // Light beige for day
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.75f, -0.6f);
        glVertex2f(-0.55f, -0.6f);
        glVertex2f(-0.55f,  0.5f);
        glVertex2f(-0.75f,  0.5f);
    glEnd();

    // Building 2 windows
    if(isNightMode) {
        glColor3f(0.9f, 0.9f, 0.6f); // Yellowish light
    } else {
        glColor3f(0.2f, 0.4f, 0.8f);
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.70f,  0.4f);
        glVertex2f(-0.60f,  0.4f);
        glVertex2f(-0.60f,  0.2f);
        glVertex2f(-0.70f,  0.2f);

        glVertex2f(-0.70f,  0.0f);
        glVertex2f(-0.60f,  0.0f);
        glVertex2f(-0.60f, -0.2f);
        glVertex2f(-0.70f, -0.2f);

        glVertex2f(-0.70f, -0.4f);
        glVertex2f(-0.60f, -0.4f);
        glVertex2f(-0.60f, -0.6f);
        glVertex2f(-0.70f, -0.6f);
    glEnd();

    // Building 3
    if(isNightMode) {
        glColor3f(0.4f, 0.5f, 0.6f);
    } else {
        glColor3f(0.6f, 0.8f, 0.9f);
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.50f, -0.6f);
        glVertex2f(-0.30f, -0.6f);
        glVertex2f(-0.30f,  0.1f);
        glVertex2f(-0.50f,  0.1f);
    glEnd();
    //Building3 window
    if(isNightMode) glColor3f(1.0f, 0.9f, 0.5f);
    else glColor3f(0.2f, 0.4f, 0.8f);
    glBegin(GL_QUADS);
        glVertex2f(-0.48f, 0.05f); glVertex2f(-0.44f, 0.05f); glVertex2f(-0.44f, -0.03f); glVertex2f(-0.48f, -0.03f);
        glVertex2f(-0.38f, 0.05f); glVertex2f(-0.34f, 0.05f); glVertex2f(-0.34f, -0.03f); glVertex2f(-0.38f, -0.03f);

        glVertex2f(-0.48f, -0.20f); glVertex2f(-0.44f, -0.20f); glVertex2f(-0.44f, -0.28f); glVertex2f(-0.48f, -0.28f);
        glVertex2f(-0.38f, -0.20f); glVertex2f(-0.34f, -0.20f); glVertex2f(-0.34f, -0.28f); glVertex2f(-0.38f, -0.28f);

        glVertex2f(-0.48f, -0.45f); glVertex2f(-0.44f, -0.45f); glVertex2f(-0.44f, -0.53f); glVertex2f(-0.48f, -0.53f);
        glVertex2f(-0.38f, -0.45f); glVertex2f(-0.34f, -0.45f); glVertex2f(-0.34f, -0.53f); glVertex2f(-0.38f, -0.53f);
    glEnd();


    // Building 4
    if(isNightMode) {
        glColor3f(0.7f, 0.4f, 0.4f);
    } else {
        glColor3f(0.9f, 0.6f, 0.6f);
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.25f, -0.6f);
        glVertex2f(-0.15f, -0.6f);
        glVertex2f(-0.15f,  0.35f);
        glVertex2f(-0.25f,  0.35f);
    glEnd();
    //bulding 04 window
if(isNightMode) {
    glColor3f(1.0f, 0.9f, 0.6f);
} else {
    glColor3f(0.2f, 0.4f, 0.8f);
}
glBegin(GL_QUADS);
// Window 1
glVertex2f(-0.23f, 0.30f); glVertex2f(-0.17f, 0.30f); glVertex2f(-0.17f, 0.15f); glVertex2f(-0.23f, 0.15f);
// Window 2
glVertex2f(-0.23f, 0.05f);  glVertex2f(-0.17f, 0.05f);  glVertex2f(-0.17f, -0.10f); glVertex2f(-0.23f, -0.10f);
// Window 3
glVertex2f(-0.23f, -0.20f); glVertex2f(-0.17f, -0.20f); glVertex2f(-0.17f, -0.35f); glVertex2f(-0.23f, -0.35f);
glEnd();

    // Building 5
    if(isNightMode) {
        glColor3f(0.4f, 0.6f, 0.5f);
    } else {
        glColor3f(0.6f, 0.9f, 0.7f);
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.10f, -0.6f);
        glVertex2f( 0.10f, -0.6f);
        glVertex2f( 0.10f,  0.25f);
        glVertex2f(-0.10f,  0.25f);
    glEnd();
    //Bulding 05 windows
    if(isNightMode) glColor3f(1.0f, 0.95f, 0.6f);
else glColor3f(0.2f, 0.4f, 0.8f);
glBegin(GL_QUADS);
// Window 1
glVertex2f(-0.08f, 0.20f); glVertex2f(0.08f, 0.20f); glVertex2f(0.08f, 0.05f); glVertex2f(-0.08f, 0.05f);
// Window 2
glVertex2f(-0.08f, -0.05f); glVertex2f(0.08f, -0.05f); glVertex2f(0.08f, -0.20f); glVertex2f(-0.08f, -0.20f);
// Window 3
glVertex2f(-0.08f, -0.30f); glVertex2f(0.08f, -0.30f); glVertex2f(0.08f, -0.45f); glVertex2f(-0.08f, -0.45f);
glEnd();

    // Building 6
    if(isNightMode) {
        glColor3f(0.5f, 0.5f, 0.7f);
    } else {
        glColor3f(0.7f, 0.7f, 0.9f);
    }

    glBegin(GL_QUADS);
        glVertex2f(0.15f, -0.6f);
        glVertex2f(0.35f, -0.6f);
        glVertex2f(0.35f,  0.45f);
        glVertex2f(0.15f,  0.45f);
    glEnd();
    //Bulding 06 wnidow

if(isNightMode) glColor3f(1.0f, 0.95f, 0.6f); // Yellow light
    else glColor3f(0.2f, 0.4f, 0.8f); // Blue for day
    glBegin(GL_QUADS);
        // Window 1
        glVertex2f(0.17f, 0.40f); glVertex2f(0.25f, 0.40f);
        glVertex2f(0.25f, 0.30f); glVertex2f(0.17f, 0.30f);

        // Window 2
        glVertex2f(0.27f, 0.40f); glVertex2f(0.33f, 0.40f);
        glVertex2f(0.33f, 0.30f); glVertex2f(0.27f, 0.30f);

        // Window 3
        glVertex2f(0.17f, 0.20f); glVertex2f(0.25f, 0.20f);
        glVertex2f(0.25f, 0.10f); glVertex2f(0.17f, 0.10f);

        // Window 4
        glVertex2f(0.27f, 0.20f); glVertex2f(0.33f, 0.20f);
        glVertex2f(0.33f, 0.10f); glVertex2f(0.27f, 0.10f);
    glEnd();
    // triangle top
    if(isNightMode) {
        glColor3f(0.3f, 0.2f, 0.2f);
    } else {
        glColor3f(0.5f, 0.3f, 0.3f);
    }

    glBegin(GL_TRIANGLES);
        glVertex2f(0.15f, 0.45f);
        glVertex2f(0.35f, 0.45f);
        glVertex2f(0.25f, 0.60f);
    glEnd();

    //Building 7
    if(isNightMode) {
        glColor3f(0.7f, 0.7f, 0.4f);
    } else {
        glColor3f(0.9f, 0.9f, 0.6f);
    }

    glBegin(GL_QUADS);
        glVertex2f(0.40f, -0.6f);
        glVertex2f(0.60f, -0.6f);
        glVertex2f(0.60f,  0.15f);
        glVertex2f(0.40f,  0.15f);
    glEnd();
   // Building 7 windows
if(isNightMode) glColor3f(1.0f, 0.95f, 0.6f); // Yellowish light
else glColor3f(0.2f, 0.4f, 0.8f); // Blue for day

glBegin(GL_QUADS);

// Window 1
glVertex2f(0.42f, 0.05f); glVertex2f(0.48f, 0.05f); glVertex2f(0.48f, -0.10f); glVertex2f(0.42f, -0.10f);
// Window 2
glVertex2f(0.52f, 0.05f); glVertex2f(0.58f, 0.05f); glVertex2f(0.58f, -0.10f); glVertex2f(0.52f, -0.10f);
// Window 3
glVertex2f(0.42f, -0.20f); glVertex2f(0.48f, -0.20f); glVertex2f(0.48f, -0.35f); glVertex2f(0.42f, -0.35f);
// Window 4
glVertex2f(0.52f, -0.20f); glVertex2f(0.58f, -0.20f); glVertex2f(0.58f, -0.35f); glVertex2f(0.52f, -0.35f);
glEnd();


    // Building 8
    if(isNightMode) {
        glColor3f(0.4f, 0.4f, 0.6f);
    } else {
        glColor3f(0.6f, 0.6f, 0.8f);
    }

    glBegin(GL_QUADS);
        glVertex2f(0.65f, -0.6f);
        glVertex2f(0.85f, -0.6f);
        glVertex2f(0.85f,  0.30f);
        glVertex2f(0.65f,  0.30f);
    glEnd();
    //Bulding 08 windows
   if(isNightMode) glColor3f(1.0f, 0.95f, 0.6f); // Night light
else glColor3f(0.2f, 0.4f, 0.8f);             // Day color

glBegin(GL_QUADS);


// Window 1
glVertex2f(0.735f, 0.15f); glVertex2f(0.795f, 0.15f);
glVertex2f(0.795f, 0.00f); glVertex2f(0.735f, 0.00f);

// Window 2
glVertex2f(0.67f, -0.1f); glVertex2f(0.73f, -0.1f);
glVertex2f(0.73f, -0.25f); glVertex2f(0.67f, -0.25f);

glEnd();
    // Building 9
    if(isNightMode) {
        glColor3f(0.6f, 0.6f, 0.6f);
    } else {
        glColor3f(0.8f, 0.8f, 0.8f);
    }

    glBegin(GL_QUADS);
        glVertex2f(0.88f, -0.6f);
        glVertex2f(1.05f, -0.6f);
        glVertex2f(1.05f,  0.25f);
        glVertex2f(0.88f,  0.25f);
    glEnd();
    // Building 9 windows
if(isNightMode) glColor3f(1.0f, 0.95f, 0.6f);
else glColor3f(0.2f, 0.4f, 0.8f);

glBegin(GL_QUADS);
// Column 1
glVertex2f(0.92f, 0.25f); glVertex2f(0.98f, 0.25f); glVertex2f(0.98f, 0.10f); glVertex2f(0.92f, 0.10f);
glVertex2f(0.92f, 0.0f);  glVertex2f(0.98f, 0.0f);  glVertex2f(0.98f, -0.15f); glVertex2f(0.92f, -0.15f);
glVertex2f(0.92f, -0.25f);glVertex2f(0.98f, -0.25f);glVertex2f(0.98f, -0.40f); glVertex2f(0.92f, -0.40f);
// Column 2
glVertex2f(1.02f, 0.25f); glVertex2f(1.08f, 0.25f); glVertex2f(1.08f, 0.10f); glVertex2f(1.02f, 0.10f);
glVertex2f(1.02f, 0.0f);  glVertex2f(1.08f, 0.0f);  glVertex2f(1.08f, -0.15f); glVertex2f(1.02f, -0.15f);
glVertex2f(1.02f, -0.25f);glVertex2f(1.08f, -0.25f);glVertex2f(1.08f, -0.40f); glVertex2f(1.02f, -0.40f);
glEnd();


//SRS
/* glColor3f(1.0f, 0.85f, 0.7f);
drawCircle(humanX + 0.03f, -0.54f, 0.025f);

glColor3f(0.2f, 0.4f, 0.8f);
glBegin(GL_QUADS);
    glVertex2f(humanX + 0.01f, -0.57f);
    glVertex2f(humanX + 0.05f, -0.57f);
    glVertex2f(humanX + 0.05f, -0.66f);
    glVertex2f(humanX + 0.01f, -0.66f);
glEnd();

glColor3f(0.1f, 0.1f, 0.1f);

// left leg
glBegin(GL_QUADS);
    glVertex2f(humanX + 0.015f, -0.66f);
    glVertex2f(humanX + 0.03f,  -0.66f);
    glVertex2f(humanX + 0.02f,  -0.75f);
    glVertex2f(humanX + 0.005f, -0.75f);
glEnd();

// right leg
glBegin(GL_QUADS);
    glVertex2f(humanX + 0.03f,  -0.66f);
    glVertex2f(humanX + 0.045f, -0.66f);
    glVertex2f(humanX + 0.055f, -0.75f);
    glVertex2f(humanX + 0.04f,  -0.75f);
glEnd();

if (umbrellaOn && rainMode)
{
    // stick
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(humanX + 0.055f, -0.55f);
        glVertex2f(humanX + 0.06f,  -0.55f);
        glVertex2f(humanX + 0.06f,  -0.45f);
        glVertex2f(humanX + 0.055f, -0.45f);
    glEnd();

    // umbrella top
    glColor3f(0.9f, 0.1f, 0.1f);
    drawCircle(humanX + 0.057f, -0.43f, 0.05f);
}

*/

// ================= HUMAN =================

// head
glColor3f(1.0f, 0.85f, 0.7f);
drawCircle(humanX + 0.03f, -0.54f, 0.025f);

// ================= COWBOY HAT =================

// hat brim
glColor3f(0.40f, 0.25f, 0.10f);
glBegin(GL_QUADS);
    glVertex2f(humanX - 0.005f, -0.52f);
    glVertex2f(humanX + 0.065f, -0.52f);
    glVertex2f(humanX + 0.065f, -0.50f);
    glVertex2f(humanX - 0.005f, -0.50f);
glEnd();

// hat crown
glBegin(GL_QUADS);
    glVertex2f(humanX + 0.015f, -0.50f);
    glVertex2f(humanX + 0.045f, -0.50f);
    glVertex2f(humanX + 0.045f, -0.46f);
    glVertex2f(humanX + 0.015f, -0.46f);
glEnd();


// ================= BODY =================
glColor3f(0.2f, 0.4f, 0.8f);
glBegin(GL_QUADS);
    glVertex2f(humanX + 0.01f, -0.57f);
    glVertex2f(humanX + 0.05f, -0.57f);
    glVertex2f(humanX + 0.05f, -0.66f);
    glVertex2f(humanX + 0.01f, -0.66f);
glEnd();


// ================= LEGS =================
glColor3f(0.1f, 0.1f, 0.1f);

// left leg
glBegin(GL_QUADS);
    glVertex2f(humanX + 0.015f, -0.66f);
    glVertex2f(humanX + 0.03f,  -0.66f);
    glVertex2f(humanX + 0.025f, -0.75f);
    glVertex2f(humanX + 0.01f,  -0.75f);
glEnd();

// right leg
glBegin(GL_QUADS);
    glVertex2f(humanX + 0.03f,  -0.66f);
    glVertex2f(humanX + 0.045f, -0.66f);
    glVertex2f(humanX + 0.05f,  -0.75f);
    glVertex2f(humanX + 0.035f, -0.75f);
glEnd();


// ================= UMBRELLA (ONLY WHEN RAIN + U PRESSED) =================
if (umbrellaOn && isRaining)
{
    // umbrella handle
    glColor3f(0.25f, 0.25f, 0.25f);
    glBegin(GL_QUADS);
        glVertex2f(humanX + 0.055f, -0.58f);
        glVertex2f(humanX + 0.062f, -0.58f);
        glVertex2f(humanX + 0.062f, -0.45f);
        glVertex2f(humanX + 0.055f, -0.45f);
    glEnd();

    // ===== UMBRELLA CANOPY (TRUE HALF-CIRCLE) =====
    glColor3f(0.85f, 0.1f, 0.1f);

    float cx = humanX + 0.058f;
    float cy = -0.43f;
    float r  = 0.055f;

    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(cx, cy);
        for (int i = 0; i <= 180; i++)
        {
            float angle = i * 3.1416f / 180.0f;
            glVertex2f(cx + r * cos(angle), cy + r * sin(angle));
        }
    glEnd();

    // canopy edge trim
    glColor3f(0.6f, 0.0f, 0.0f);
    glBegin(GL_LINES);
        glVertex2f(cx - r, cy);
        glVertex2f(cx + r, cy);
    glEnd();
}



    // Trees - darker at night
    if(isNightMode) {
        glColor3f(0.35f, 0.17f, 0.05f); // Dark brown
    } else {
        glColor3f(0.55f, 0.27f, 0.07f); // Light brown
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.90f, -0.80f);
        glVertex2f(-0.87f, -0.80f);
        glVertex2f(-0.87f, -0.65f);
        glVertex2f(-0.90f, -0.65f);
    glEnd();

    if(isNightMode) {
        glColor3f(0.0f, 0.3f, 0.0f); // Dark green
    } else {
        glColor3f(0.0f, 0.6f, 0.0f); // Light green
    }

    glBegin(GL_TRIANGLES);
        glVertex2f(-0.95f, -0.65f);
        glVertex2f(-0.82f, -0.65f);
        glVertex2f(-0.885f, -0.55f);
    glEnd();

    // Tree 2 trunk
    if(isNightMode) {
        glColor3f(0.35f, 0.17f, 0.05f);
    } else {
        glColor3f(0.55f, 0.27f, 0.07f);
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.15f, -0.80f);
        glVertex2f(-0.12f, -0.80f);
        glVertex2f(-0.12f, -0.65f);
        glVertex2f(-0.15f, -0.65f);
    glEnd();

    // Tree 2 leaves
    if(isNightMode) {
        glColor3f(0.0f, 0.35f, 0.0f);
    } else {
        glColor3f(0.0f, 0.7f, 0.0f);
    }

    glBegin(GL_TRIANGLES);
        glVertex2f(-0.20f, -0.65f);
        glVertex2f(-0.07f, -0.65f);
        glVertex2f(-0.135f, -0.54f);
    glEnd();

    // Tree 3 trunk
    if(isNightMode) {
        glColor3f(0.35f, 0.17f, 0.05f);
    } else {
        glColor3f(0.55f, 0.27f, 0.07f);
    }

    glBegin(GL_QUADS);
        glVertex2f(0.55f, -0.80f);
        glVertex2f(0.58f, -0.80f);
        glVertex2f(0.58f, -0.65f);
        glVertex2f(0.55f, -0.65f);
    glEnd();

    // Tree 3 leaves
    if(isNightMode) {
        glColor3f(0.0f, 0.3f, 0.0f);
    } else {
        glColor3f(0.0f, 0.65f, 0.0f);
    }

    glBegin(GL_TRIANGLES);
        glVertex2f(0.50f, -0.65f);
        glVertex2f(0.63f, -0.65f);
        glVertex2f(0.565f, -0.54f);
    glEnd();

    // Street Lamps - only show light glow at night
    // Lamp 1 pole
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(-0.65f, -0.80f);
        glVertex2f(-0.63f, -0.80f);
        glVertex2f(-0.63f, -0.40f);
        glVertex2f(-0.65f, -0.40f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-0.65f, -0.40f);
        glVertex2f(-0.58f, -0.40f);
        glVertex2f(-0.58f, -0.38f);
        glVertex2f(-0.65f, -0.38f);
    glEnd();

    // Lamp head - brighter at night
    if(isNightMode) {
        glColor3f(1.0f, 1.0f, 0.8f); // Bright yellow
    } else {
        glColor3f(1.0f, 0.9f, 0.5f); // Pale yellow
    }

    glBegin(GL_QUADS);
        glVertex2f(-0.60f, -0.38f);
        glVertex2f(-0.56f, -0.38f);
        glVertex2f(-0.56f, -0.35f);
        glVertex2f(-0.60f, -0.35f);
    glEnd();

    // Light glow - only visible at night
    if(isNightMode) {
        glColor3f(1.0f, 1.0f, 0.7f);
        glBegin(GL_TRIANGLES);
            glVertex2f(-0.61f, -0.38f);
            glVertex2f(-0.55f, -0.38f);
            glVertex2f(-0.58f, -0.65f);
        glEnd();
    }

    // Lamp 2
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(-0.05f, -0.80f);
        glVertex2f(-0.03f, -0.80f);
        glVertex2f(-0.03f, -0.40f);
        glVertex2f(-0.05f, -0.40f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-0.05f, -0.40f);
        glVertex2f( 0.02f, -0.40f);
        glVertex2f( 0.02f, -0.38f);
        glVertex2f(-0.05f, -0.38f);
    glEnd();

    if(isNightMode) {
        glColor3f(1.0f, 1.0f, 0.8f);
    } else {
        glColor3f(1.0f, 0.9f, 0.5f);
    }

    glBegin(GL_QUADS);
        glVertex2f( 0.00f, -0.38f);
        glVertex2f( 0.04f, -0.38f);
        glVertex2f( 0.04f, -0.35f);
        glVertex2f( 0.00f, -0.35f);
    glEnd();

    if(isNightMode) {
        glColor3f(1.0f, 1.0f, 0.7f);
        glBegin(GL_TRIANGLES);
            glVertex2f(-0.01f, -0.38f);
            glVertex2f( 0.05f, -0.38f);
            glVertex2f( 0.02f, -0.65f);
        glEnd();
    }

    // Lamp 3
    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
        glVertex2f(0.54f, -0.80f);
        glVertex2f(0.56f, -0.80f);
        glVertex2f(0.56f, -0.40f);
        glVertex2f(0.54f, -0.40f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(0.54f, -0.40f);
        glVertex2f(0.61f, -0.40f);
        glVertex2f(0.61f, -0.38f);
        glVertex2f(0.54f, -0.38f);
    glEnd();

    if(isNightMode) {
        glColor3f(1.0f, 1.0f, 0.8f);
    } else {
        glColor3f(1.0f, 0.9f, 0.5f);
    }

    glBegin(GL_QUADS);
        glVertex2f(0.59f, -0.38f);
        glVertex2f(0.63f, -0.38f);
        glVertex2f(0.63f, -0.35f);
        glVertex2f(0.59f, -0.35f);
    glEnd();

    if(isNightMode) {
        glColor3f(1.0f, 1.0f, 0.7f);
        glBegin(GL_TRIANGLES);
            glVertex2f(0.58f, -0.38f);
            glVertex2f(0.64f, -0.38f);
            glVertex2f(0.61f, -0.65f);
        glEnd();
    }

    // ROAD WITH TWO LANES
    glColor3f(0.1f, 0.1f, 0.1f);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.8f);
        glVertex2f( 1.0f, -0.8f);
        glVertex2f( 1.0f, -0.6f);
        glVertex2f(-1.0f, -0.6f);
    glEnd();

    // Lane divider (yellow line)
    glColor3f(1.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.7f);
        glVertex2f( 1.0f, -0.7f);
        glVertex2f( 1.0f, -0.69f);
        glVertex2f(-1.0f, -0.69f);
    glEnd();

    // ROAD WHITE DASHES FOR BOTH LANES
    glColor3f(1.0f, 1.0f, 1.0f);

    // TOP LANE dashes (-0.66f center)
    glBegin(GL_QUADS);
        glVertex2f(-0.9f, -0.65f);
        glVertex2f(-0.7f, -0.65f);
        glVertex2f(-0.7f, -0.63f);
        glVertex2f(-0.9f, -0.63f);

        glVertex2f(-0.5f, -0.65f);
        glVertex2f(-0.3f, -0.65f);
        glVertex2f(-0.3f, -0.63f);
        glVertex2f(-0.5f, -0.63f);

        glVertex2f(-0.1f, -0.65f);
        glVertex2f( 0.1f, -0.65f);
        glVertex2f( 0.1f, -0.63f);
        glVertex2f(-0.1f, -0.63f);

        glVertex2f( 0.3f, -0.65f);
        glVertex2f( 0.5f, -0.65f);
        glVertex2f( 0.5f, -0.63f);
        glVertex2f( 0.3f, -0.63f);

        glVertex2f( 0.7f, -0.65f);
        glVertex2f( 0.9f, -0.65f);
        glVertex2f( 0.9f, -0.63f);
        glVertex2f( 0.7f, -0.63f);
    glEnd();

    // BOTTOM LANE dashes (-0.74f center)
    glBegin(GL_QUADS);
        glVertex2f(-0.9f, -0.73f);
        glVertex2f(-0.7f, -0.73f);
        glVertex2f(-0.7f, -0.71f);
        glVertex2f(-0.9f, -0.71f);

        glVertex2f(-0.5f, -0.73f);
        glVertex2f(-0.3f, -0.73f);
        glVertex2f(-0.3f, -0.71f);
        glVertex2f(-0.5f, -0.71f);

        glVertex2f(-0.1f, -0.73f);
        glVertex2f( 0.1f, -0.73f);
        glVertex2f( 0.1f, -0.71f);
        glVertex2f(-0.1f, -0.71f);

        glVertex2f( 0.3f, -0.73f);
        glVertex2f( 0.5f, -0.73f);
        glVertex2f( 0.5f, -0.71f);
        glVertex2f( 0.3f, -0.71f);

        glVertex2f( 0.7f, -0.73f);
        glVertex2f( 0.9f, -0.73f);
        glVertex2f( 0.9f, -0.71f);
        glVertex2f( 0.7f, -0.71f);
    glEnd();

    // Draw moving cars on different lanes
    drawMovingCar1();  // Red car on bottom lane
    drawMovingCar2();  // Blue car on top lane

    // Grass area below road
    if(isNightMode) {
        glColor3f(0.1f, 0.4f, 0.1f); // Dark green for night
    } else {
        glColor3f(0.2f, 0.8f, 0.2f); // Bright green for day
    }

    glBegin(GL_QUADS);
        glVertex2f(-1.0f, -0.9f);
        glVertex2f( 1.0f, -0.9f);
        glVertex2f( 1.0f, -0.8f);
        glVertex2f(-1.0f, -0.8f);
    glEnd();

    // Draw bank
    drawBank();

    // Draw river
    drawRiver();

    // Draw boats
    drawBoats();

    //my part------------------------
     drawRain();
   snowDraw();
   drawThunder();
   drawAirplane();
   drawPlane();



    glutSwapBuffers();
//----------------------------------------------


    glFlush();
    drawAirplane();

}
//------------------------------------------------------------------------
void initGL()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);
}
//-------------------------------------------------

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 480);
    glutInitWindowPosition(80, 50);
    glutCreateWindow("City Scenery ");
    glutTimerFunc(16, updatePlane, 0);

     // ← random seed
    initRain();

    glutDisplayFunc(display);
    glutTimerFunc(16, updatePlane, 0);
    glutIdleFunc(update);

    glutTimerFunc(25, update, 0);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    makeSnow();
    srand(time(NULL));
    initGL();
    glutKeyboardFunc(keyboard);   //srs_ for human functions
    glutTimerFunc(30, walkHuman, 0);  //srs_ for human functions
    //glutTimerFunc(30, timer, 0); //SRS_FOR WINDMILL
    glutTimerFunc(16, updateWindmill, 0);
    glutKeyboardFunc(keyboard);
glutTimerFunc(16, updatePlane, 0);

    glutTimerFunc(0, updatePlane, 0);


    glutMainLoop();
    return 0;
}

