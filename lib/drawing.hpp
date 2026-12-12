#pragma once

#include <GL/glew.h>
#include <cmath>

namespace PS {

    class Draw {
    public:

        // Triangle
        static void Triangle(float x1, float y1,float x2, float y2,float x3, float y3) {
            glBegin(GL_TRIANGLES);
            glVertex2f(x1, y1);
            glVertex2f(x2, y2);
            glVertex2f(x3, y3);
            glEnd();
        }

        // Rectangle
        static void Rectangle(float x, float y, float width, float height) {
            glBegin(GL_QUADS);
            glVertex2f(x,         y);
            glVertex2f(x + width, y);
            glVertex2f(x + width, y + height);
            glVertex2f(x,         y + height);
            glEnd();
        }

        // Square
        static void Square(float x, float y, float size) {
            Rectangle(x, y, size, size);
        }

        // Line
        static void Line(float x1, float y1, float x2, float y2) {
            glBegin(GL_LINES);
            glVertex2f(x1, y1);
            glVertex2f(x2, y2);
            glEnd();
        }

        // Point
        static void Point(float x, float y) {
            glBegin(GL_POINTS);
            glVertex2f(x, y);
            glEnd();
        }

        // Circle
        static void Circle(float x, float y, float radius, int segments = 36) {
            if (segments < 3) return;

            glBegin(GL_TRIANGLE_FAN);
                glVertex2f(x, y);

                for (int i = 0; i <= segments; i++) {
                    float angle = 2.0f * 3.14159265f * i / segments;

                    glVertex2f(x + radius * cosf(angle),y + radius * sinf(angle));
                }
            glEnd();
        }

        // Triangle using center and size
        static void Triangle(float x, float y, float size) {
            Triangle(
                x, y + size,
                x - size, y - size,
                x + size, y - size
            );
        }

    };

}
