#define GL_SILENCE_DEPRECATION

#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>

static int Day = 0, Time = 0;

void CalcDay()
{
    Time += 30;
    Day += 1;
    if (Time >= 360)
        Time = 0;
}

void MyDisplay()
{
    CalcDay();
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();   // CTM = I -> 스택에 CTM = I Push
    glColor3f(1.0, 0.3, 0.3);
    glutWireSphere(0.2, 20, 16);
    glPushMatrix(); // CTM = I -> 스택에 CTM = I Puah
        // glLoadIdentity -> 위의 변환을 무시하고 새로 시작
        glRotatef((GLfloat) Day, 0.0, 1.0, 0.0);    // CTM = I * R(D)
        glTranslatef (0.7, 0.0, 0.0);   // CTM = I * R(D) * T(1)
        glRotatef((GLfloat) Time, 0.0, 1.0, 0.0);   // CTM = I * R(D) T(1) R(T)
        glColor3f(0.5, 0.6, 0.7);
        glutWireSphere(0.1, 10, 8); // 2번 구 Draw CTM = I가 CTM = IRTR이 됨.
        glPushMatrix(); // CTM = I * R(D) * T(1) * R(T) -> 스택에 CTM = IRTR Push
            glRotatef((GLfloat) Time, 0.0, 1.0, 0.0);   // CTM = IRTRR
            glTranslatef (0.2, 0.0, 0.0);   // CTM = IRTRRT
            glColor3f(0.9, 0.8, 0.2);
            glutWireSphere(0.04, 10, 8);    // 3번구
    
    // 스택 결과
    // | CTM = IRTRRT   |
    // | CTM = IRTR     |
    // | CTM = I        |
    // |________________|
        glPopMatrix();  // 만약 위에서 glLoadIdentity 를 했을 경우 다시 이전 상태가 불러와짐
    glPopMatrix();
    glutSwapBuffers();
}

void MyKeyboard (unsigned char key, int x, int y) {
    switch (key) {
        case 'd':
            Day = (Day + 10) % 360;
            glutPostRedisplay();
            break;
        case 't':
            Time = (Time + 5) % 360;
            glutPostRedisplay();
            break;
        case 'a':
            Day = (Day + 10) % 360;
            Time = (Time + 5) % 360;
            glutPostRedisplay();
            break;
        default:
            break;
    }
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize (500, 500);
    glutInitWindowPosition (0, 0);
    glutCreateWindow("OpenGL Sample Drawing");
    
    glClearColor (1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    
    glutDisplayFunc(MyDisplay);
    glutIdleFunc(MyDisplay);
    glutKeyboardFunc(MyKeyboard);
    glutMainLoop();
    
    return 0;
}
