#define GL_SILENCE_DEPRECATION

#include <GLUT/glut.h>
#include <OpenGL/gl.h>

void MyDisplay()
{
    glClear (GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glColor3f(1, 0, 0);
    // ㅅ
    glPushMatrix();
        glTranslatef(-0.4, 0.5, 0);
        glRotatef(45, 0, 0, 1);
        glScaled(3, 1, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    glPushMatrix();
        glTranslatef(-0.115, 0.5, 0);
        glRotatef(-45, 0, 0, 1);
        glScaled(3, 1, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    
    // ㅣ
    glColor3f(0, 1, 0);
    glPushMatrix();
        glTranslatef(0.4, 0.5, 0);
        glScaled(1, 4, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    // ㅁ
    
    glColor3f(0, 0, 1);
    glPushMatrix();
        glTranslatef(0, -0.1, 0);
        glScaled(4, 1, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    
    glPushMatrix();
        glTranslatef(-0.3, -0.25, 0);
        glScaled(1, 2, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    
    glPushMatrix();
        glTranslatef(0, -0.4, 0);
        glScaled(4, 1, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    
    glPushMatrix();
        glTranslatef(0.3, -0.25, 0);
        glScaled(1, 2, 1);
        glutSolidCube(0.2);
    glPopMatrix();
    glutSwapBuffers();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("OpenGL Sample Drawing");
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glutDisplayFunc(MyDisplay);
    glutMainLoop();
    return 0;
}

