#include "includer.h"
#include "GraphicObject.h"
#include "Data.h"
#include "Display.h"
#include "Simulation.h"


using namespace glm;
using namespace std;




void main(int argc, char** argv)
{
	setlocale(LC_ALL, "ru");

	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH | GLUT_MULTISAMPLE);

	glutInitWindowSize(800, 600);
	glutCreateWindow("Labirint");
	// инициализаци€ GLEW
	GLenum err = glewInit();
	if (GLEW_OK != err)
	{
		printf("Error: %s\n", glewGetErrorString(err));
	}
	printf("Status: Using GLEW %s\n", glewGetString(GLEW_VERSION));
	// проверка поддержки расширени€ дл€ работы с буфером VBO
	if (GLEW_ARB_vertex_buffer_object) {
		printf("VBO is supported");
	};

	// базова€ инициализаци€ данных
	initData();

	// регистраци€ callback-ов
	glutDisplayFunc(display);
	glutReshapeFunc(reshape);
	//// симул€ци€ Ч вызываетс€ максимально часто
	glutIdleFunc(simulation);


	// основной цикл обработки сообщений ќ—
	glutMainLoop();

	
};


