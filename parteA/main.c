
#include <GL/glut.h>

// PARTE A

void initLuz()
{
    /* Configuración de iluminación: se ejecuta una sola vez */

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);

    GLfloat posLuz[] = {4.0, 6.0, 5.0, 1.0};
    GLfloat difusa[] = {0.9, 0.9, 0.9, 1.0};

    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);

    glEnable(GL_COLOR_MATERIAL);
}

/**
¿Cuáles líneas van en initLuz() (se ejecutan una sola vez)
y cuáles en display() (cada frame)?

En initLuz() van:
glEnable(GL_LIGHTING);
glEnable(GL_LIGHT0);
glEnable(GL_DEPTH_TEST);
glLightfv(GL_LIGHT0, GL_POSITION, posLuz);
glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);
glEnable(GL_COLOR_MATERIAL);

En display() van:
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
gluLookAt(0, 2, 7, 0, 0, 0, 0, 1, 0);
glColor3f(0.8, 0.3, 0.2);
glutSolidSphere(1.0, 30, 30);

Las primeras instrucciones configuran la iluminación y sus
propiedades. Las de display() se ejecutan cada vez que se
redibuja la escena.
*/

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    /* Posición de la cámara */
    gluLookAt(0, 2, 7,
              0, 0, 0,
              0, 1, 0);

    /**
¿Por qué glEnable(GL_LIGHTING) debe ir antes de dibujar?

Porque activa el sistema de iluminación de OpenGL.
Debe habilitarse antes de dibujar para que los objetos
reciban los efectos de la iluminación.
*/

    glColor3f(0.8, 0.3, 0.2);

    glutSolidSphere(1.0, 30, 30);

    /**
¿Qué pasaría si quitas glEnable(GL_DEPTH_TEST)?

OpenGL no comprobaría correctamente qué objetos están
delante o detrás de otros. Podrían aparecer partes de
objetos que deberían estar ocultas.
*/

    /**
¿Qué componente de la luz controla el punto de brillo
(el reflejo)?

El componente especular GL_SPECULAR, que produce los
reflejos brillantes sobre la superficie del objeto.
*/

    glutSwapBuffers();
}

/* Configuración de la proyección de la cámara */
void reshape(int ancho, int alto)
{
    if (alto == 0)
        alto = 1;

    glViewport(0, 0, ancho, alto);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, (float)ancho / (float)alto, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

void init()
{
    glClearColor(0.1, 0.1, 0.1, 1.0);
    initLuz();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(700, 500);
    glutCreateWindow("Parte A - Iluminacion OpenGL");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}

