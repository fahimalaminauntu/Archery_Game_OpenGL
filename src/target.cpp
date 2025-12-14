// FILE: src/target.cpp
#include "target.h"

// ========================
// Midpoint Circle Algorithm
// ========================
static void drawMidpointCircle(float cx, float cy, float radius) {
    int x = 0;
    int y = (int)radius;
    int d = 1 - (int)radius;

    glBegin(GL_POINTS);
    while (x <= y) {
        glVertex2f(cx + x, cy + y);
        glVertex2f(cx + y, cy + x);
        glVertex2f(cx - x, cy + y);
        glVertex2f(cx - y, cy + x);
        glVertex2f(cx + x, cy - y);
        glVertex2f(cx + y, cy - x);
        glVertex2f(cx - x, cy - y);
        glVertex2f(cx - y, cy - x);

        if (d < 0) {
            d += (2 * x) + 3;
        } else {
            d += (2 * (x - y)) + 5;
            y--;
        }
        x++;
    }
    glEnd();
}

// ========================
// Constructor
// ========================
Target::Target(float tx, float ty, float r, bool move, float spd)
 : x(tx), y(ty), radius(r), moving(move), speed(spd), direction(1.0f) {}

// ========================
// Movement Update
// ========================
void Target::update(float dt) {
    if (moving) {
        x += speed * direction * dt;
        if (x > 750 || x < 550)
            direction *= -1.0f;
    }
}

// ========================
// DRAW USING MIDPOINT CIRCLE
// ========================
void Target::draw() const {
    glPointSize(2.0f);

    // Outer ring – White
    glColor3f(1, 1, 1);
    drawMidpointCircle(x, y, radius);

    // Black ring
    glColor3f(0, 0, 0);
    drawMidpointCircle(x, y, radius * 0.80f);

    // Blue ring
    glColor3f(0, 0, 1);
    drawMidpointCircle(x, y, radius * 0.60f);

    // Red ring
    glColor3f(1, 0, 0);
    drawMidpointCircle(x, y, radius * 0.40f);

    // Yellow center
    glColor3f(1, 1, 0);
    drawMidpointCircle(x, y, radius * 0.20f);
}

// ========================
// HIT DETECTION LOGIC
// ========================
int Target::checkHit(float ax, float ay) const {
    float dx = ax - x;
    float dy = ay - y;
    float dist = std::sqrt(dx*dx + dy*dy);

    if (dist <= radius * 0.2f) return 10; // Yellow
    if (dist <= radius * 0.5f) return 7;  // Red + Blue
    if (dist <= radius)       return 5;  // Outer rings

    return 0;
}
