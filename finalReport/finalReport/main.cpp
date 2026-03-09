//* mac
#define GL_SILENCE_DEPRECATION

#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#include <math.h>

/*/ windows
#include <glut.h>
#include <glu.h>
#include <math.h>
//*/

// 맥 환경에서 작성 된 코드다 보니 include 부분에서 오류가 날 수 있습니다.

#define Deg2Rad (M_PI / 180)


bool bShouldStop = false;
float Speed = 0.5;
float Angle = 0;
float x = 0, z = 0, y = 0;
float Radius = 1.0;

void CalculateCameraPos()
{
    if(bShouldStop)
        return;
    
    Angle += Speed;
    
    if(360 <= Angle)
        Angle = 0;
    
    x = cos(Angle * Deg2Rad) * Radius;
    y = cos(Angle * Deg2Rad) * sin(Angle * Deg2Rad) * Radius;
    z = sin(Angle * Deg2Rad) * Radius;
}

void LightSpec()
{
    GLfloat global_ambient[] = {0.1, 0.1, 0.1, 1.0};
    
    GLfloat light0_ambient[] = {0.5, 0.4, 0.3, 1.0};
    GLfloat light0_diffuse[] = {0.5, 0.4, 0.3, 1.0};
    GLfloat light0_specular[] = {1.0, 1.0, 0, 1.0};

    GLfloat light1_ambient[] = {0.0, 0.0, 0.0, 1.0};
    GLfloat light1_diffuse[] = {0.5, 0.2, 0.3, 1.0};
    GLfloat light1_specular[] = {0.0, 0.0, 1.0, 1.0};

    glShadeModel(GL_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);

    glEnable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);

    glEnable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_AMBIENT, light1_ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, light1_specular);
    

    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
}

void AddTeapot(GLfloat x, GLfloat y, GLfloat z, GLfloat size)
{
    GLfloat teapot_ambient[] = {0.3, 0.3, 0.3, 1.0};
    GLfloat teapot_diffuse[] = {0.8, 0.8, 0.8, 1.0};
    GLfloat teapot_specular[] = {0.5, 0.5, 0.5, 1.0};
    GLfloat teapot_shininess[] = {25.0};
    
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_AMBIENT, teapot_ambient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, teapot_diffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, teapot_specular);
        glMaterialfv(GL_FRONT, GL_SHININESS, teapot_shininess);
        
        glTranslatef(x, y, z);
        glutSolidTeapot(size);
    glPopMatrix();
}


void Display()
{
    CalculateCameraPos();
    LightSpec();
    
    GLfloat lightPosition0[] = { 0, 0, 0, 1 };
    GLfloat lightPosition1[] = { 1.5, 0, 1.5, 0 };
    
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition0);
    glLightfv(GL_LIGHT1, GL_POSITION, lightPosition1);
    
    glShadeModel(GL_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    gluLookAt(x, y, z, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    glPushMatrix();
    AddTeapot(1, 1, -0.2, 0.5);
    AddTeapot(-1, -0.5, 0.3, 0.5);
    glPopMatrix();
    
    GLfloat bulb_ambient[] = { 0, 0, 0, 1 };
    GLfloat bulb_diffuse[] = { 0, 0, 0, 1 };
    GLfloat bulb_specular[] = { 1, 1, 1, 0 };
    GLfloat bulb_shininess[] = { 0 };

    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_AMBIENT, bulb_ambient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, bulb_diffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, bulb_specular);
        glMaterialfv(GL_FRONT, GL_SHININESS, bulb_shininess);
        
        glDisable(GL_LIGHTING);
        glColor3f(1.0f, 1.0f, 0.0f);
        glTranslatef(lightPosition0[0], lightPosition0[1], lightPosition0[2]);
        glutSolidSphere(0.1f, 10, 10);
        glEnable(GL_LIGHTING);
    
        glDisable(GL_LIGHTING);
        glColor3f(0, 0, 1);
        glTranslatef(lightPosition1[0], lightPosition1[1], lightPosition1[2]);
        glutSolidSphere(0.1f, 10, 10);
        glEnable(GL_LIGHTING);

    glPopMatrix();
    
    glFlush();
}

void Reshape(int width, int height)
{
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-3.0, 3.0, -3.0, 3.0, -3.0, 3.0);
    glMatrixMode(GL_MODELVIEW);
}

void KeyBoard(unsigned char key, int x, int y){
    switch (key) {
            
        case 'a':
            bShouldStop = !bShouldStop;
            break;
        default:
            break;
    }
    glutPostRedisplay();
}
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitWindowSize(600, 600);
    glutInitWindowPosition(100, 100);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA | GLUT_DEPTH);
    
    glutCreateWindow("Final Report 202230444 심교남");
    
    glClearColor(0, 0, 0, 0);
    
    glutDisplayFunc(Display);
    glutIdleFunc(Display);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(KeyBoard);
    glutMainLoop();
}
