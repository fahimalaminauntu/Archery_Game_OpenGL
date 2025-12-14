#include "bow.h"
#include <cmath>
#include <algorithm>
#include <iostream>

// ==========================
// Bresenham Line Algorithm
// ==========================
static void bresenhamLine(float x1, float y1, float x2, float y2)
{
    int ix1 = (int)x1, iy1 = (int)y1;
    int ix2 = (int)x2, iy2 = (int)y2;

    int dx = abs(ix2 - ix1);
    int dy = abs(iy2 - iy1);
    int sx = (ix1 < ix2) ? 1 : -1;
    int sy = (iy1 < iy2) ? 1 : -1;
    int err = dx - dy;

    glBegin(GL_POINTS);
    while (true)
    {
        glVertex2i(ix1, iy1);

        if (ix1 == ix2 && iy1 == iy2)
            break;

        int e2 = 2 * err;
        if (e2 > -dy)
        {
            err -= dy;
            ix1 += sx;
        }
        if (e2 < dx)
        {
            err += dx;
            iy1 += sy;
        }
    }
    glEnd();
}

Bow::Bow(float startX, float startY)
    : x(startX), y(startY), angle(45), power(0), charging(false) {}

void Bow::draw()
{
    // Draw bow shape (unchanged)
    drawBowShape();

    // Draw string USING BRESENHAM
    drawString();

    // Draw charging arrow along the string
    if (charging)
    {
        float pullDist = -power / 8.0f;
        float arrowX = x + cos(angle * M_PI / 180) * pullDist;
        float arrowY = y + bowHeight / 2 + sin(angle * M_PI / 180) * pullDist;

        glPushMatrix();
        glTranslatef(arrowX, arrowY, 0);
        glRotatef(angle, 0, 0, 1);

        // Shaft
        glColor3f(0.5f, 0.25f, 0.1f);
        glLineWidth(4);
        glBegin(GL_LINES);
        glVertex2f(0, 0);
        glVertex2f(80, 0);
        glEnd();

        // Arrowhead
        glColor3f(0.8f, 0, 0);
        glBegin(GL_TRIANGLES);
        glVertex2f(85, 0);
        glVertex2f(70, 5);
        glVertex2f(70, -5);
        glEnd();

        // Fletching
        glColor3f(0.2f, 0.6f, 1.0f);
        glBegin(GL_TRIANGLES);
        glVertex2f(0, 0);
        glVertex2f(-10, 6);
        glVertex2f(10, 0);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2f(0, 0);
        glVertex2f(-10, -6);
        glVertex2f(10, 0);
        glEnd();

        glPopMatrix();
    }

    // Draw all flying arrows using Arrow class
    for (auto &arrow : arrows)
        arrow.draw();

    if (charging)
        drawTrajectory();

    if (charging)
        drawPowerIndicator();
}

void Bow::update(float dt)
{
    for (auto &arrow : arrows)
        arrow.update(dt);

    arrows.erase(
        std::remove_if(arrows.begin(), arrows.end(),
                       [](Arrow &a)
                       { return !a.isActive(); }),
        arrows.end());
}

// Controls
void Bow::aimUp()
{
    if (angle < 80)
        angle += 2;
}
void Bow::aimDown()
{
    if (angle > 10)
        angle -= 2;
}
void Bow::increasePower() { power = std::min(power + 20, maxPower); }
void Bow::decreasePower() { power = std::max(power - 20, 0.0f); }
void Bow::startCharge()
{
    charging = true;
    power = 0;
}

// Release arrow
void Bow::releaseCharge()
{
    if (!charging)
        return;
    charging = false;

    float pullDist = -power / 8.0f;
    float arrowX = x + cos(angle * M_PI / 180) * pullDist;
    float arrowY = y + bowHeight / 2 + sin(angle * M_PI / 180) * pullDist;

    Arrow newArrow(arrowX, arrowY);
    newArrow.shoot(angle, power);
    arrows.push_back(newArrow);

    std::cout << "Arrow fired: power=" << power << "\n";
    power = 0;
}

void Bow::drawBowShape() const
{
    glColor3f(0.5f, 0.2f, 0);
    glLineWidth(5);
    glBegin(GL_LINE_STRIP);
    int segments = 20;
    for (int i = 0; i <= segments; i++)
    {
        float t = (float)i / segments;
        glVertex2f(x + sin(t * M_PI) * bowWidth, y + t * bowHeight);
    }
    glEnd();
}

void Bow::drawString() const
{
    glColor3f(0.1f, 0.1f, 0.1f);

    float topX = x + sin(M_PI) * bowWidth;
    float topY = y + bowHeight;
    float bottomX = x + sin(0) * bowWidth;
    float bottomY = y;

    float pullDist = charging ? -power / 8.0f : 0;
    float midX = x + cos(angle * M_PI / 180) * pullDist;
    float midY = y + bowHeight / 2 + sin(angle * M_PI / 180) * pullDist;

    // Use Bresenham instead of GL_LINES
    bresenhamLine(topX, topY, midX, midY);
    bresenhamLine(midX, midY, bottomX, bottomY);
}

void Bow::drawTrajectory() const
{
    glColor3f(1, 0, 0);
    glPointSize(3);
    glBegin(GL_POINTS);

    float simX = x + cos(angle * M_PI / 180) * power / 8;
    float simY = y + bowHeight / 2 + sin(angle * M_PI / 180) * power / 8;
    float vX = power * cos(angle * M_PI / 180);
    float vY = power * sin(angle * M_PI / 180);
    float g = gravity;
    float dt = 0.05f;

    for (int i = 0; i < 100; i++)
    {
        glVertex2f(simX, simY);
        vY += g * dt;
        simX += vX * dt;
        simY += vY * dt;
        if (simY < 0)
            break;
    }

    glEnd();
}

// bow speed indecator.
void Bow::drawPowerIndicator() const
{
    float w = 100, h = 10;
    float filled = (power / maxPower) * w;

    glColor3f(0.3f, 0.3f, 0.3f);
    glBegin(GL_QUADS);
    glVertex2f(x, y - 20);
    glVertex2f(x + w, y - 20);
    glVertex2f(x + w, y - 10);
    glVertex2f(x, y - 10);
    glEnd();

    glColor3f(0, 1, 0);
    glBegin(GL_QUADS);
    glVertex2f(x, y - 20);
    glVertex2f(x + filled, y - 20);
    glVertex2f(x + filled, y - 10);
    glVertex2f(x, y - 10);
    glEnd();
}
