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

float baseAngle = 90;
float CamAzimuth = baseAngle;
float CamElevation = 0;
float CamDistance = 5;
float xPos = 0.0f;
float yPos = 0.0f;

#define Deg2Rad (M_PI / 180)

float GetXPos()
{
    return CamDistance * cos(CamElevation * Deg2Rad) * cos(CamAzimuth * Deg2Rad);
}
float GetZPos()
{
    return CamDistance * cos(CamElevation * Deg2Rad) * sin(CamAzimuth * Deg2Rad);
}


void LightSpec()
{
    GLfloat global_ambient[] = {0.1, 0.1, 0.1, 1.0};
    
    GLfloat light0_ambient[] = {0, 0, 0.3, 1.0};
    GLfloat light0_diffuse[] = {0, 0, 0.3, 1.0};
    GLfloat light0_specular[] = {0.5, 0.5, 0.5, 1.0};

    GLfloat light1_ambient[] = {0.0, 0.0, 0.0, 1.0};
    GLfloat light1_diffuse[] = {1.0, 0.5, 0.5, 1.0};
    GLfloat light1_specular[] = {1, 1, 1, 1.0};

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

void AddTeapot(GLfloat x, GLfloat y, GLfloat z)
{
    GLfloat teapot_ambient[] = {0.5, 0.5, 0.5, 1.0};
    GLfloat teapot_diffuse[] = {0.5, 0.5, 0.5, 1.0};
    GLfloat teapot_specular[] = {0.5, 0.5, 0.5, 1.0};
    GLfloat teapot_shininess[] = {125.0};
    
    glPushMatrix();
        glMaterialfv(GL_FRONT, GL_AMBIENT, teapot_ambient);
        glMaterialfv(GL_FRONT, GL_DIFFUSE, teapot_diffuse);
        glMaterialfv(GL_FRONT, GL_SPECULAR, teapot_specular);
        glMaterialfv(GL_FRONT, GL_SHININESS, teapot_shininess);
        
        glTranslatef(x, y + 0.5, z);
        glutSolidTeapot(0.3);
    glPopMatrix();
}


void MyDisplay()
{
    LightSpec();
    
    GLfloat lightPosition0[] = { 0, 5, 0, 1 };
    GLfloat lightPosition1[] = { 3, 3, 3, 0 };
    
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    
    glShadeModel(GL_SMOOTH);
    glEnable(GL_DEPTH_TEST);
    gluLookAt(xPos + GetXPos(), yPos, GetZPos(), xPos, yPos, 0, 0, 1, 0);
    
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition0);
    glLightfv(GL_LIGHT1, GL_POSITION, lightPosition1);
    
    // 받침대
    glPushMatrix();
        glDisable(GL_LIGHTING);
        glTranslatef(0, 0, 0);
        glTranslatef(0, -0.5, 0);
        glColor3f(0.5, 0.5, 0.5);
        glScalef(3, 1, 3);
        glutSolidCube(1);
        glTranslatef(0, 0.8, 0);
        glRotatef(90, 1, 0, 0);
        glColor3f(0.8, 0.8, 0.8);
        glutSolidCone(0.5, 0.5, 10, 10);
        glRotatef(-90, 1, 0, 0);
        glScalef(1, 0.01, 1);
        glutSolidSphere(0.5, 100, 100);
        glEnable(GL_LIGHTING);
    glPopMatrix();
    
    glPushMatrix();
    AddTeapot(0, 0, 0);
    AddTeapot(-1, 0, 0);
    AddTeapot(0, 0, 1);
    AddTeapot(1, 0, 0);
    AddTeapot(0, 0, -1);
    glPopMatrix();
    
    glFlush();
}

void MyReshape(int width, int height)
{
    glViewport(0, 0, (GLsizei)width, (GLsizei)height);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    
    gluPerspective(90.0, 1.0, 0.1, 10.0);
    glMatrixMode(GL_MODELVIEW);
}

void MyKeyBoard(unsigned char key, int x, int y){
    switch (key) {
        // 회전
        case 'z':
            CamAzimuth += 10;
            if (180 < CamAzimuth)
                CamAzimuth = 180;
            break;
        case 'x':
            CamAzimuth -= 10;
            if (CamAzimuth < -180)
                CamAzimuth = -180;
            break;
            
        // 이동
        case 'a':
            xPos -= 0.5;
            break;
        case 'd':
            xPos += 0.5;
            break;
        case 'w':
            yPos += 0.5;
            break;
        case 's':
            yPos -= 0.5;
            break;
        default:
            break;
    }
    glutPostRedisplay();
}
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitWindowSize(1000, 1000);
    glutInitWindowPosition(100, 100);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA | GLUT_DEPTH);
    
    glutCreateWindow("기말시험 202230444 심교남");
    
    glClearColor(0, 0, 0, 0);
    
    glutDisplayFunc(MyDisplay);
    glutReshapeFunc(MyReshape);
    glutKeyboardFunc(MyKeyBoard);
    glutMainLoop();
}
