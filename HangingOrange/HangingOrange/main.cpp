#define GL_SILENCE_DEPRECATION

#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>

void DrawOrange(){
    glutWireTeapot(1.0f);
}

void MyDisplay( ){
    glClear (GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glScalef(0.1, 0.1, 0.1);
    glColor3f(1.0f, 0.5f, 0.0f);
    DrawOrange();
    
    glPushMatrix();
        glTranslatef(4.0, 4.0, 0.0);
        DrawOrange();
    
        glPushMatrix();
            glTranslatef(6.0, -2.0, 0.0);
            glRotatef(45, 0.0, 0.0, 1.0);
            glScalef(2.0, 2.0, 2.0);
            DrawOrange();
        glPopMatrix();
    
    glPopMatrix();
    
    glTranslatef(0.0, -2.0, 0.0);
    DrawOrange();
    glutSwapBuffers();
}


int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize (1000, 1000);
    glutInitWindowPosition (0, 0);
    glutCreateWindow("Drawing Hung Orange");
    glClearColor (1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity( );
    glutDisplayFunc(MyDisplay);
    glutMainLoop( );
    return 0;
}
