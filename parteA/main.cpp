
#include <GL/glut.h>

// Configuracion de la luz
void initLuz() {
    GLfloat posLuz[] = {4.0, 6.0, 5.0, 1.0};
    GLfloat difusa[] = {0.9, 0.9, 0.9, 1.0};

    // Encender la iluminacion general
    glEnable(GL_LIGHTING);

    // Activar la fuente de luz numero 0
    glEnable(GL_LIGHT0);

    // Configurar posicion de la luz
    glLightfv(GL_LIGHT0, GL_POSITION, posLuz);

    // Configurar componente difusa
    glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa);

    // Permitir que glColor3f defina el color del material
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    // Activar el calculo de profundidad
    glEnable(GL_DEPTH_TEST);
}

// Dibujar la escena
void display() {
    // Limpiar pantalla y buffer de profundidad
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glLoadIdentity();

    // Posicionar la camara
    gluLookAt(0, 2, 7,
              0, 0, 0,
              0, 1, 0);

    // Color de la esfera
    glColor3f(0.8, 0.3, 0.2);

    // Dibujar esfera
    glutSolidSphere(1.0, 30, 30);

    glutSwapBuffers();
}

// Configuracion inicial
void init() {
    glClearColor(0.1, 0.1, 0.1, 1.0);
    initLuz();
}

// Ajustar perspectiva
void reshape(int w, int h) {
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(45.0, (float)w / h, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutInitWindowSize(800, 600);
    glutCreateWindow("Parte A - Iluminacion OpenGL");

    init();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutMainLoop();

    return 0;
}

/*
RESPUESTAS:

1. ¿Cuales lineas van en initLuz() y cuales en display()?

En initLuz() van:
- glEnable(GL_LIGHTING)
- glEnable(GL_LIGHT0)
- glLightfv(GL_LIGHT0, GL_POSITION, posLuz)
- glLightfv(GL_LIGHT0, GL_DIFFUSE, difusa)
- glEnable(GL_COLOR_MATERIAL)
- glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE)
- glEnable(GL_DEPTH_TEST)

Estas instrucciones configuran la iluminacion y se ejecutan
una sola vez.

En display() van:
- glClear()
- glLoadIdentity()
- gluLookAt()
- glColor3f()
- glutSolidSphere()
- glutSwapBuffers()

Estas instrucciones preparan y dibujan cada frame.

2. ¿Por que glEnable(GL_LIGHTING) debe ir antes de dibujar?

Porque activa el sistema de iluminacion de OpenGL.
Si se dibuja antes de activarlo, los objetos no recibiran
el calculo de iluminacion.

3. ¿Que pasaria si quitas glEnable(GL_DEPTH_TEST)?

OpenGL no comprobaria la profundidad de los objetos.
Esto provocaria que algunos objetos se dibujen encima
de otros incorrectamente, aunque esten mas lejos.

4. ¿Que componente de la luz controla el punto de brillo?

La componente especular (GL_SPECULAR).
Esta representa el reflejo brillante de la luz
sobre la superficie del objeto.
*/

