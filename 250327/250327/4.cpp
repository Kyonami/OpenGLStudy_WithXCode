#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>

GLfloat MyVertices[8][3] = {
    { -0.5, -0.5, 0.5 },
    { -0.5, 0.5, 0.5 },
    { 0.5, 0.5, 0.5 },
    { 0.5, -0.5, 0.5 },
    { -0.5, -0.5, -0.5 },
    { -0.5, 0.5, -0.5 },
    { 0.5, 0.5, -0.5 },
    { 0.5, -0.5, -0.5 }
};

GLfloat MyColors[8][3] = {
    { 0.0, 0.0, 0.0 },
    { 1.0, 0.0, 0.0 },
    { 1.0, 1.0, 0.0 },
    { 0.0, 1.0, 0.0 },
    { 0.0, 1.0, 1.0 },
    { 0.0, 0.0, 1.0 },
    { 1.0, 0.0, 1.0 },
    { 1.0, 1.0, 1.0 }
};

GLubyte MyVertexList[24] = {
    0, 3, 2, 1,
    2, 3, 7, 6,
    0, 4, 7, 3,
    1, 2, 6, 5,
    4, 5, 6, 7,
    0, 1, 5, 4
};

void MyDisplay()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glFrontFace(GL_CCW);
    glEnable(GL_CULL_FACE);
    glEnableClientState(GL_COLOR_ARRAY);
    glEnableClientState(GL_VERTEX_ARRAY);
    glColorPointer(3, GL_FLOAT, 0, MyColors);
    glVertexPointer(3, GL_FLOAT, 0, MyVertices);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glRotatef(30.0, 1.0, 1.0, 1.0);
    for(GLint i = 0; i < 6; i++)
        glDrawElements(GL_POLYGON, 4, GL_UNSIGNED_BYTE, &MyVertexList[4*i]);
    glFlush();
}


int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB);
    glutInitWindowSize(300, 300);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("OpenGL Drawing Example");
    glClearColor (0.5, 0.5, 0.5, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0);
    glutDisplayFunc(MyDisplay);
    glutMainLoop();
    return 0;
}



//#define GL_SILENCE_DEPRECATION
//#include <GLUT/glut.h>
//
//GLfloat Delta = 0.0;
//
//void MyDisplay()
//{
//    glClear(GL_COLOR_BUFFER_BIT);
//    glBegin(GL_POLYGON);
//        glColor3f(0.0, 0.5, 0.8);
//        glVertex3f(-1.0 + Delta, -0.5, 0.0);
//        glVertex3f(0.0 + Delta, -0.5, 0.0);
//        glVertex3f(0.0 + Delta, 0.5, 0.0);
//        glVertex3f(-1.0 + Delta, 0.5, 0.0);
//    glEnd();
//    glutSwapBuffers();
//}
//
//void MyTimer(int Value)
//{
//    Delta = Delta + 0.001;
//    glutPostRedisplay();
//    glutTimerFunc(40, MyTimer, 1);
//}
//
//int main(int argc, char** argv)
//{
//    glutInit(&argc,argv);
//    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
//    glutInitWindowSize(300, 300);
//    glutInitWindowPosition(0, 0);
//    glutCreateWindow("OpenGL Drawing Example");
//    glClearColor (1.0, 1.0, 1.0, 1.0);
//    glMatrixMode(GL_PROJECTION);
//    glLoadIdentity();
//    glOrtho(-1.0, 1.0, -1.0, 1.0, 1.0, -1.0);
//    glutDisplayFunc(MyDisplay);
//    glutTimerFunc(40, MyTimer, 1);
//    glutMainLoop();
//    return 0;
//}
//
//
