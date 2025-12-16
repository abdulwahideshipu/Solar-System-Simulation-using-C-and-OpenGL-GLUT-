//Abdul Wahide Shipu
//id: 213-115-016
//CSE 56 (C)
//CGIP PROJECT
//Solar System Simulation using C++ and OpenGL (GLUT)


#include <GL/glut.h>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <cstdlib>

const int WINDOW_WIDTH=1200;
const int WINDOW_HEIGHT=800;
bool showOrbits=true;
bool showLabels=true;
bool isPaused=false;
float globalSpeed =1.0f;
float cameraAngleX=20.0f, cameraAngleY= -30.0f;
float cameraDistance =45.0f;
const int TIMER_MS=16;

struct Star{
    float x,y,z;
    float r,g,b;
    float size;
};
const int STAR_COUNT=1500;
Star stars[STAR_COUNT];

struct Planet{
    const char* name;
    float radius;
    float orbitRadius;
    float orbitSpeed;
    float selfSpeed;
    float angleOrbit;
    float angleSelf;
    float color[3];
};

Planet planets[]={
{"Mercury", 0.4f, 6.0f, 47.4f, 10.0f, 0.0f, 0.0f, {0.6f, 0.6f, 0.65f} },
{"Venus", 0.7f, 8.5f, 35.0f, -6.5f, 0.0f, 0.0f, {0.95f, 0.8f, 0.5f} },
{"Earth", 0.75f, 11.5f, 29.8f, 23.0f, 0.0f, 0.0f, {0.1f, 0.5f, 1.0f} },
{"Mars", 0.5f, 14.5f, 24.1f, 24.6f, 0.0f, 0.0f, {0.9f, 0.3f, 0.1f} },
{"Jupiter", 2.2f, 20.0f, 13.1f, 9.9f, 0.0f, 0.0f, {0.85f, 0.6f, 0.4f} },
{"Saturn", 1.9f, 26.0f, 9.7f, 10.7f, 0.0f, 0.0f, {0.9f, 0.85f, 0.6f} },
{"Uranus", 1.4f, 32.0f, 6.8f, -15.0f, 0.0f, 0.0f, {0.3f, 0.9f, 0.9f} },
{"Neptune", 1.3f, 37.0f, 5.4f, 15.0f, 0.0f, 0.0f, {0.2f, 0.2f, 0.85f} }
};
const int PLANET_COUNT = sizeof(planets)/sizeof(Planet);

float sunRadius= 3.0f;
float sunColor[3] ={1.0f, 0.6f, 0.1f};

void printInstructions(){
printf("Solar System Simulation Controls:\n");
printf("Arrow Keys  : Rotate camera\n");
printf("z / x       : Zoom in / out\n");
printf("p           : Pause / Resume\n");
printf("+ / -       : Increase / Decrease Speed\n");
printf("r           : Reset System\n");
printf("l           : Toggle Labels\n");
printf("o           : Toggle Orbits\n");
printf("ESC         : Exit\n");
}

void initStars(){
    for(int i=0; i<STAR_COUNT;++i){
        float theta =(float)(rand()%360)*3.14159f/180.0f;
        float phi =(float)(rand()%180)*3.14159f/180.0f;
        float dist =120.0f + (float)(rand()%250);
        stars[i].x =dist * sinf(phi) *cosf(theta);
        stars[i].y = (dist * sinf(phi) *sinf(theta))*0.8f;
        stars[i].z =dist * cosf(phi);
        int colorType = rand() %4;
        if(colorType == 0){ stars[i].r=1.0f; stars[i].g=1.0f; stars[i].b=1.0f; }
        else if(colorType == 1) { stars[i].r=0.8f; stars[i].g=0.8f; stars[i].b=1.0f; }
        else if(colorType == 2) { stars[i].r=1.0f; stars[i].g=0.9f; stars[i].b=0.8f; }
        else { stars[i].r=1.0f; stars[i].g=0.8f; stars[i].b=0.8f; }
        stars[i].size = (rand() % 100 < 10) ? 2.5f : 1.2f;
    }
}

void drawText(const char* text, float x, float y, float z){
    if(!showLabels) return;
    glDisable(GL_LIGHTING); glDisable(GL_DEPTH_TEST);
    glColor3f(1.0f, 1.0f, 1.0f);
    glRasterPos3f(x, y, z);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, *c);
    }
    glEnable(GL_DEPTH_TEST); glEnable(GL_LIGHTING);
}

void drawSaturnRing(float innerRadius, float outerRadius){
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.8f, 0.75f, 0.65f, 0.65f);
    glBegin(GL_TRIANGLE_STRIP);
    for (int i=0; i<=360; i+=5) {
        float theta =i * 3.14159f / 180.0f;
        glVertex3f(cosf(theta)*innerRadius, 0.0f, sinf(theta)*innerRadius);
        glVertex3f(cosf(theta)*outerRadius, 0.0f, sinf(theta)*outerRadius);
    }
    glEnd();
    glColor4f(0.0f, 0.0f, 0.0f, 0.4f);
    float mid = innerRadius + (outerRadius-innerRadius)*0.7f;
    glBegin(GL_LINE_LOOP);
    for (int i=0; i<=360; i+=5) {
        float theta = i * 3.14159f / 180.0f;
        glVertex3f(cosf(theta)*mid, 0.01f, sinf(theta)*mid);
    }
    glEnd();
    glDisable(GL_BLEND); glEnable(GL_LIGHTING);
}

void initGL(){
    glEnable(GL_DEPTH_TEST); glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_LIGHTING); glEnable(GL_LIGHT0);
    GLfloat lightPos[] ={ 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    GLfloat ambient[] ={ 0.2f, 0.2f, 0.2f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glMaterialf(GL_FRONT, GL_SHININESS, 50.0f);
    glClearColor(0.002f, 0.002f, 0.005f, 1.0f);
    glEnable(GL_POINT_SMOOTH);
    glHint(GL_POINT_SMOOTH_HINT, GL_NICEST);
    initStars();
}

void drawOrbitRing(float radius) {
    const int SEGMENTS =180;
    glBegin(GL_LINE_LOOP);
    for (int i=0; i<SEGMENTS; ++i) {
        float theta =2.0f *3.14159265f* float(i)/float(SEGMENTS);
        glVertex3f(radius *cosf(theta), 0.0f, radius *sinf(theta));
    }
    glEnd();
}

void drawPlanet(const Planet &p){
    glColor3fv(p.color);
    glPushMatrix();
    glRotatef(p.angleOrbit, 0.0f, 1.0f, 0.0f);
    glTranslatef(p.orbitRadius, 0.0f, 0.0f);
    drawText(p.name, 0.0f, p.radius + 0.8f, 0.0f);
    glPushMatrix();
    glRotatef(p.angleSelf, 0.0f, 1.0f, 0.0f);
    glutSolidSphere(p.radius, 30, 30);
    glPopMatrix();
    if (strcmp(p.name, "Saturn") == 0) {
        glPushMatrix();
        glRotatef(45.0f, 1.0f, 0.0f, 0.0f);
        drawSaturnRing(p.radius*1.3f, p.radius*2.2f);
        glPopMatrix();
    }
    glPopMatrix();
}

void drawSun() {
    glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    drawText("Sun", 0.0f, sunRadius + 1.2f, 0.0f);
    glColor3fv(sunColor);
    glutSolidSphere(sunRadius, 50, 50);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.3f);
    glutSolidSphere(sunRadius * 1.3f, 40, 40);
    glColor4f(sunColor[0], sunColor[1], sunColor[2], 0.15f);
    glutSolidSphere(sunRadius * 1.6f, 40, 40);
    glDisable(GL_BLEND);
    glPopAttrib();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    glTranslatef(0.0f,-5.0f, -cameraDistance);
    glRotatef(cameraAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(cameraAngleY, 0.0f, 1.0f, 0.0f);
    GLfloat lightPos[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glPushAttrib(GL_ENABLE_BIT);
    glDisable(GL_LIGHTING);
    glPointSize(1.0f);
    glBegin(GL_POINTS);
    for(int i=0; i<STAR_COUNT; ++i) {
        if(stars[i].size < 2.0f) {
            glColor3f(stars[i].r, stars[i].g, stars[i].b);
            glVertex3f(stars[i].x, stars[i].y, stars[i].z);
        }
    }
    glEnd();
    glPointSize(2.5f);
    glBegin(GL_POINTS);
    for(int i=0; i<STAR_COUNT; ++i){
        if(stars[i].size >=2.0f) {
            glColor3f(stars[i].r, stars[i].g, stars[i].b);
            glVertex3f(stars[i].x, stars[i].y, stars[i].z);
        }
    }
    glEnd();
    glPopAttrib();
    if(showOrbits) {
        glDisable(GL_LIGHTING);
        glColor4f(1.0f, 1.0f, 1.0f, 0.1f);
        glEnable(GL_BLEND);
        for (int i=0; i<PLANET_COUNT; ++i) drawOrbitRing(planets[i].orbitRadius);
        glDisable(GL_BLEND);
        glEnable(GL_LIGHTING);
    }
    drawSun();
    for (int i=0; i<PLANET_COUNT; ++i) drawPlanet(planets[i]);
    glutSwapBuffers();
}

void updateAnimation(int value){
    if (!isPaused) {
        float dt = TIMER_MS / 1000.0f;
        for (int i=0; i<PLANET_COUNT; ++i) {
            planets[i].angleOrbit += planets[i].orbitSpeed * dt * globalSpeed;
            if (planets[i].angleOrbit >= 360.0f) planets[i].angleOrbit -= 360.0f;
            planets[i].angleSelf += planets[i].selfSpeed * dt * globalSpeed;
            if (planets[i].angleSelf >= 360.0f) planets[i].angleSelf -= 360.0f;
        }
    }
    glutPostRedisplay();
    glutTimerFunc(TIMER_MS, updateAnimation,0);
}

void keyboard(unsigned char key, int x, int y){
    switch (key){
        case 27: exit(0); break;
        case 'p': case 'P': isPaused = !isPaused;
            printf(isPaused ? "Paused\n" : "Resumed\n"); break;
        case '+': globalSpeed *=1.2f; printf("Speed: %.2f\n", globalSpeed); break;
        case '-': globalSpeed /=1.2f;
            if (globalSpeed < 0.1f) globalSpeed =0.1f;
            printf("Speed: %.2f\n", globalSpeed); break;
        case 'r': case 'R':
            cameraAngleX=20.0f; cameraAngleY=-30.0f; cameraDistance=45.0f;
            globalSpeed=1.0f; isPaused=false;
            printf("System Restored\n"); break;
        case 'o': case 'O': showOrbits = !showOrbits; break;
        case 'l': case 'L': showLabels = !showLabels; break;
        case 'z': case 'Z':
            cameraDistance -= 2.0f;
            if (cameraDistance < 10.0f) cameraDistance = 10.0f; break;
        case 'x': case 'X': cameraDistance += 2.0f; break;
    }
    glutPostRedisplay();
}

void specialKeys(int key, int x, int y){
    switch (key) {
        case GLUT_KEY_LEFT: cameraAngleY -= 5.0f; break;
        case GLUT_KEY_RIGHT: cameraAngleY += 5.0f; break;
        case GLUT_KEY_UP: cameraAngleX -= 5.0f; break;
        case GLUT_KEY_DOWN: cameraAngleX += 5.0f; break;
    }
    glutPostRedisplay();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    float aspect = (float)w / (float)h;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0f, aspect, 0.1f, 1000.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int main(int argc, char** argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutCreateWindow("Solar System Simulation");
    initGL();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(TIMER_MS, updateAnimation, 0);
    printInstructions();
    glutMainLoop();
    return 0;
}
