#define GL_SILENCE_DEPRECATION

#include <GLUT/glut.h>
#include <OpenGL/gl.h>

void InitLight()
{
    //  조명 효과를 위해 물건의 재질의 특성을 설정하는 작업,  재질의 반사계수 설정
    GLfloat mat_diffuse[] = {0.5, 0.4, 0.3, 1.0};
    GLfloat mat_specular[] = {1.0, 1.0, 1.0, 1.0};
    GLfloat mat_ambient[] = {0.5, 0.4, 0.3, 1.0};
    GLfloat mat_shininess[] = {50.0};

    //  조명 효과를 위해 조명의 특성을 설정하는 작업,  불빛의 특성을 설정
    GLfloat light_specular[] = {1.0, 1.0, 1.0, 1.0};
    GLfloat light_diffuse[] = {0.8, 0.8, 0.8, 1.0};
    GLfloat light_ambient[] = {0.3, 0.3, 0.3, 1.0};
    GLfloat light_position[] = {-3, 2, 3.0, 0.0};

    glShadeModel(GL_SMOOTH);   // 면을 구성하는 모든 픽셀들의 밝기를 계산하는 빠른 방법으로 구로드세이딩 기법을 사용한다는 의미
    glEnable(GL_LIGHTING);     // 조명 효과를 지금부터 적용하겠다는 선언
    glEnable(GL_LIGHT0);       // 조명에 불이 들어오게 한다는 의미 위에 0번 조명의 불을 켠다는 의미
                               
    // 0번 조명의 불빛의 세기와 위치를 지정하는 부분
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);
    glLightfv(GL_LIGHT0, GL_AMBIENT, light_ambient);
    
    // 재질의 반사계수를 지정하는 부분  - 조명과 연계되어 밝기가 계산됨.
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

// 가시성을 지정하는 프로시져
void InitVisibility()
{
    glEnable(GL_CULL_FACE);     // 지금부터 후면 제거를 시작하겠다는 의미 (즉 후면제거 기능을 온 시킨다는 의미)
    glFrontFace(GL_CCW);         // 후면과 전면을 구분하는 기준을 설정.  즉 폴리곤을 시계방향으로 꼭지점의 순서를 정한 것이 전면이라는 의미
    glCullFace(GL_BACK);        // 후면을 제거하는 작업을 하라 는 명령어
    glEnable(GL_DEPTH_TEST);    // 은면제거를 시작하라는 명령어 (은면제거 기능을 온 시켜 은면제거를 시작하게됨)
}

void MyDisplay()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // 은면제거에 사용될 z버퍼를 초기화 하는 작업, 그림을 새로 그릴때 마다 은면제거를 해야하기 때문
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0.0, 0.4, 0.5,
              0.0, -0.5, -1.0,
              0.0, 1.0, 0.0);   // 카메라의 위치와 좌표를 결정하는 명령어, 시점 좌표계가 만들어짐
    glutSolidTeapot(0.58);      // 주전자를 그리라는 명령어 (괄호안의 값은 크기(주전자의 반지름 크기???)를 말함)
    
    glFlush();
    
    glBegin(GL_POLYGON);    // 사각형 그리기
        glVertex3f(0.5, -0.5, 0.8);
        glVertex3f(0.5, 0.5, 0.8);
        glVertex3f(-0.5, 0.5, 0);
        glVertex3f(-0.5, -0.5, 0);
    glEnd();
    
    glFlush();  // 지금까지의 내용을 바탕으로 그림을 그려라 하는 말. 즉 설정된 내용에 따라 그림을 그려 화면에 보여줘라 하는 명령어
}

// 윈도우의 크기가 변경될 때마다 뷰볼륨에 대한 정의를 통해 투영을 하는 방법을 함께 지정함.
void MyReshape (int w, int h)
{
    glViewport(0, 0, (GLsizei) w, (GLsizei) h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 2.0);
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA | GLUT_DEPTH);  // 은면제거를 위해 DEPTH 버퍼를 추가한다는 내용
    glutInitWindowSize(700, 700);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("OpenGL Sample Drawing");
    glClearColor(0.5, 0.5, 0.5, 0.0);
    InitLight();        // 조명 시설의 초기화 함수
    InitVisibility();   // 가시성에 대한 초기화 함수
    glutDisplayFunc(MyDisplay);
    glutReshapeFunc(MyReshape);
    glutMainLoop();
    return 0;
}
