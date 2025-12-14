#include <GL/glut.h>
#include <math.h>
#include <stdio.h>
#include <stdbool.h>

// global constant :
#define PI 3.1415926535
#define SCREEN_SIZE 100.0f
#define FARMER_HEIGHT 15.0f

// global variable:
float windmill_angle = 0.0f;
float boat_position = -100.0f;
float shear_factor = 0.0f;
float bird_pos = 0.0f;
float sun_y_pos = -100.0f;
float day_cycle = 0.0f;
float farmer_pos = -90.0f;
float farmer_leg_swing = 0.0f;
bool going_right = true;

// day color variable use korechi
float sky_r = 0.0f, sky_g = 0.0f, sky_b = 0.2f;


// algorithm implement korechi

// Midpoint Circle Algorithm
void midpointCircle(float cx, float cy, float radius) {
    float x = 0;
    float y = radius;
    float p = 1.25 - radius;

    glBegin(GL_POINTS);
    while (x <= y) {
        // 8-way symmetry
        glVertex2f(cx + x, cy + y);
        glVertex2f(cx - x, cy + y);
        glVertex2f(cx + x, cy - y);
        glVertex2f(cx - x, cy - y);
        glVertex2f(cx + y, cy + x);
        glVertex2f(cx - y, cy + x);
        glVertex2f(cx + y, cy - x);
        glVertex2f(cx - y, cy - x);

        if (p < 0) {
            p += 2 * x + 3;
        } else {
            p += 2 * (x - y) + 5;
            y--;
        }
        x++;
    }
    glEnd();
}

// DDA Line Algorithm use korechi
void DDA_Line(float x1, float y1, float x2, float y2) {
    float dx = x2 - x1;
    float dy = y2 - y1;
    float steps;
    float x_inc, y_inc, x = x1, y = y1;
    int k;

    if (fabs(dx) > fabs(dy))
        steps = fabs(dx);
    else
        steps = fabs(dy);

    x_inc = dx / steps;
    y_inc = dy / steps;

    glBegin(GL_POINTS);
    for (k = 0; k <= steps; k++) {
        glVertex2f(x, y);
        x += x_inc;
        y += y_inc;
    }
    glEnd();
}

// object drawing function use korechi


void drawHouse(float x, float y) {

    glColor3f(1.0, 0.9, 0.5);
    glBegin(GL_QUADS);
        glVertex2f(x - 20.0, y);
        glVertex2f(x + 20.0, y);
        glVertex2f(x + 20.0, y + 20.0);
        glVertex2f(x - 20.0, y + 20.0);
    glEnd();


    glColor3f(0.8, 0.0, 0.0);
    glBegin(GL_TRIANGLES);
        glVertex2f(x - 25.0, y + 20.0);
        glVertex2f(x + 25.0, y + 20.0);
        glVertex2f(x, y + 35.0);
    glEnd();


    glColor3f(0.5, 0.3, 0.1);
    glBegin(GL_QUADS);
        glVertex2f(x - 5.0, y);
        glVertex2f(x + 5.0, y);
        glVertex2f(x + 5.0, y + 10.0);
        glVertex2f(x - 5.0, y + 10.0);
    glEnd();
}

// (Trees)
void drawTree(float x, float y) {

    glColor3f(0.4, 0.2, 0.0);
    glBegin(GL_QUADS);
        glVertex2f(x - 3.0, y);
        glVertex2f(x + 3.0, y);
        glVertex2f(x + 3.0, y + 25.0);
        glVertex2f(x - 3.0, y + 25.0);
    glEnd();

    glPushMatrix();
        glTranslatef(x, y + 25.0, 0.0);

        GLfloat shear_m[16] = {
            1.0, shear_factor * 0.5, 0.0, 0.0,
            0.0, 1.0, 0.0, 0.0,
            0.0, 0.0, 1.0, 0.0,
            0.0, 0.0, 0.0, 1.0
        };
        glMultMatrixf(shear_m);

        // (GL_POLYGON)
        glColor3f(0.0, 0.5, 0.0);
        glutSolidSphere(15.0, 15, 15);

    glPopMatrix();
}

// (Farmer - Animated Object)
void drawFarmer(float x, float y) {
    glPushMatrix();
        glTranslatef(x, y, 0.0);


        glColor3f(0.8, 0.0, 0.0);
        glutSolidSphere(2.0, 10, 10);


        glColor3f(0.0, 0.0, 0.8);
        glBegin(GL_QUADS);
            glVertex2f(-3.0, -FARMER_HEIGHT / 2.0f);
            glVertex2f(3.0, -FARMER_HEIGHT / 2.0f);
            glVertex2f(3.0, 0.0);
            glVertex2f(-3.0, 0.0);
        glEnd();


        glPushMatrix();
            glTranslatef(-1.5f, -FARMER_HEIGHT / 2.0f, 0.0f);
            glRotatef(farmer_leg_swing, 0.0f, 0.0f, 1.0f);
            glColor3f(0.5, 0.5, 0.5);
            glBegin(GL_QUADS);
                glVertex2f(-1.0, -FARMER_HEIGHT / 2.0f);
                glVertex2f(1.0, -FARMER_HEIGHT / 2.0f);
                glVertex2f(1.0, 0.0);
                glVertex2f(-1.0, 0.0);
            glEnd();
        glPopMatrix();


        glPushMatrix();
            glTranslatef(1.5f, -FARMER_HEIGHT / 2.0f, 0.0f);
            glRotatef(-farmer_leg_swing, 0.0f, 0.0f, 1.0f);
            glColor3f(0.5, 0.5, 0.5);
            glBegin(GL_QUADS);
                glVertex2f(-1.0, -FARMER_HEIGHT / 2.0f);
                glVertex2f(1.0, -FARMER_HEIGHT / 2.0f);
                glVertex2f(1.0, 0.0);
                glVertex2f(-1.0, 0.0);
            glEnd();
        glPopMatrix();

    glPopMatrix();
}


void drawBirds() {
    glColor3f(0.1, 0.1, 0.1);
    glPointSize(2.0);
    glPushMatrix();
    glTranslatef(bird_pos, 0.0, 0.0);


    float base_y = 60.0f;
    float wing_span = 5.0f;


    DDA_Line(10.0f, base_y, 10.0f - wing_span, base_y + wing_span);
    DDA_Line(10.0f, base_y, 10.0f + wing_span, base_y + wing_span);


    DDA_Line(30.0f, base_y + 5.0f, 30.0f - wing_span, base_y + 5.0f + wing_span);
    DDA_Line(30.0f, base_y + 5.0f, 30.0f + wing_span, base_y + 5.0f + wing_span);

    glPopMatrix();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glColor3f(sky_r, sky_g, sky_b);
    glBegin(GL_QUADS);
        glVertex2f(-SCREEN_SIZE, SCREEN_SIZE);
        glVertex2f(SCREEN_SIZE, SCREEN_SIZE);

        glColor3f(sky_r * 0.9, sky_g * 0.9, sky_b * 0.9);
        glVertex2f(SCREEN_SIZE, -SCREEN_SIZE);
        glVertex2f(-SCREEN_SIZE, -SCREEN_SIZE);
    glEnd();


    glPushMatrix();
        glTranslatef(0.0, sun_y_pos, 0.0);

        if (sun_y_pos > -50.0f) {
            glColor3f(1.0, 0.8, 0.0);
        } else {
            glColor3f(0.7, 0.7, 0.9);
        }
        glutSolidSphere(10.0, 20, 20);
    glPopMatrix();


    glColor3f(0.4, 0.3, 0.1);
    glBegin(GL_QUADS);
        glVertex2f(-SCREEN_SIZE, -SCREEN_SIZE);
        glVertex2f(SCREEN_SIZE, -SCREEN_SIZE);
        glVertex2f(SCREEN_SIZE, -40.0);
        glVertex2f(-SCREEN_SIZE, -40.0);
    glEnd();


    glColor3f(0.0, 0.2, 0.9);
    glBegin(GL_QUADS);
        glVertex2f(-SCREEN_SIZE, -80.0);
        glVertex2f(SCREEN_SIZE, -80.0);
        glVertex2f(SCREEN_SIZE, -70.0);
        glVertex2f(-SCREEN_SIZE, -70.0);
    glEnd();


    drawHouse(-70.0, -40.0);

    drawTree(-30.0, -40.0);
    drawTree(70.0, -40.0);


    drawFarmer(farmer_pos, -40.0 + FARMER_HEIGHT / 2.0f);


    drawBirds();

    glutSwapBuffers();
}


void timer(int value) {

    windmill_angle += 5.0f;
    if (windmill_angle > 360.0f) windmill_angle -= 360.0f;

    shear_factor = 0.05 * sin((float)glutGet(GLUT_ELAPSED_TIME) / 500.0f);

    bird_pos += 1.0f;
    if (bird_pos > SCREEN_SIZE + 50.0f) {
        bird_pos = -SCREEN_SIZE - 50.0f;
    }

    // (Translation & Rotation)
    if (going_right) {
        farmer_pos += 0.3f;
        if (farmer_pos > 80.0f) going_right = false;
    } else {
        farmer_pos -= 0.3f;
        if (farmer_pos < -80.0f) going_right = true;
    }


    farmer_leg_swing = 10.0f * sin((float)glutGet(GLUT_ELAPSED_TIME) / 100.0f);


    // (Sunrise Cycle)
    day_cycle += 0.001f;
    if (day_cycle > 2.0f) day_cycle = 0.0f;

    // sun_y_pos
    sun_y_pos = 100.0f * sin(day_cycle * PI);

    float t = (sun_y_pos + 100.0f) / 200.0f; // -100 to 100 থেকে 0.0f to 1.0f


    float day_r = 0.5f, day_g = 0.7f, day_b = 1.0f;

    float night_r = 0.0f, night_g = 0.0f, night_b = 0.2f;


    if (t < 0.5f) {
        sky_r = night_r * (1.0f - t * 2.0f) + day_r * t * 2.0f;
        sky_g = night_g * (1.0f - t * 2.0f) + day_g * t * 2.0f;
        sky_b = night_b * (1.0f - t * 2.0f) + day_b * t * 2.0f;
    } else {

        sky_r = day_r;
        sky_g = day_g;
        sky_b = day_b;
    }


    glutPostRedisplay();
    glutTimerFunc(10, timer, 0);
}



void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-SCREEN_SIZE, SCREEN_SIZE, -SCREEN_SIZE, SCREEN_SIZE);
    glMatrixMode(GL_MODELVIEW);
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Animated Rural Village Scene with Sunrise");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    glutMainLoop();

    return 0;
}
