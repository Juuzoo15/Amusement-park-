#include <GL/glut.h>
#include <cmath>
#include <vector>
#include <cstdio>
#define PI 3.1416
using namespace std;



float gTime = 0.0f;
bool nightMode = false;
float carSpeed = 230.0f;       // World units per second
float carProgress = 250.0f;

float ferrisTime = 0.0f;
float coasterTime = 0.0f;
float dropTime = 0.0f;


bool ferrisRunning = true;
bool coasterRunning = true;
bool dropRunning = true;
bool headlightsOn = false;


// Rgb to 0-1
void setColorRaw(float r, float g, float b, float a = 1.0f){

    glColor4f(r / 255.0f, g / 255.0f, b / 255.0f, a);
}



void Circle(float cx, float cy, float rx, float ry)
{
    glBegin(GL_POLYGON);

    for (int i = 0; i < 360; i++)
    {
        float angle = i * PI / 180.0f;

        float x = cx + rx * cos(angle);
        float y = cy + ry * sin(angle);

        glVertex2f(x, y);
    }

    glEnd();
}

void CircleOutline(float cx, float cy, float r)
{
    glBegin(GL_LINE_LOOP);

    for (int i = 0; i < 360; i++)
    {
        float angle = i * PI / 180.0f;

        float x = cx + r * cos(angle);
        float y = cy + r * sin(angle);

        glVertex2f(x, y);
    }

    glEnd();
}





// Clouds -- DONE

void Circle_Cloud(float cx, float cy, float radius)
{
    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(cx, cy);

    for (int i = 0; i <= 360; i++)
    {
        float angle = i * PI / 180.0f;

        float x = cx + radius * cos(angle);
        float y = cy + radius * sin(angle);

        glVertex2f(x, y);
    }

    glEnd();
}

void Cloud(float x, float y, float s = 1.0f)
{
    if (nightMode)
        setColorRaw(137, 151, 184);
    else
        setColorRaw(242, 250, 252);

    // Center
    Circle_Cloud(x, y, 28 * s);

    // Left
    Circle_Cloud(x - 22 * s, y - 4 * s, 18 * s);

    // Right
    Circle_Cloud(x + 22 * s, y - 4 * s, 20 * s);
}

// Clouds moving
void MovingClouds()
{
    const float startX[] = { -25.0f, 285.0f, 600.0f, 915.0f };
    const float cloudY[] = { 610.0f, 635.0f, 565.0f, 620.0f };
    const float cloudScale[] = { 1.10f, 0.85f, 1.05f, 0.90f };
    const float cloudSpeed[] = { 22.0f, 17.0f, 25.0f, 20.0f };

    const float travelWidth = 1280.0f + 150.0f;

    for (int i = 0; i < 4; ++i)
    {
        float x = fmodf(startX[i] + gTime * cloudSpeed[i] + 80.0f,
                        travelWidth) - 80.0f;

        Cloud(x, cloudY[i], cloudScale[i]);
    }
}




// Night sky
void SkyAndCity() {
    if (nightMode) {

        //  night sky
        glBegin(GL_QUADS);
        setColorRaw(8, 13, 38);
        glVertex2f(0, 720);
        glVertex2f(1280, 720);
        setColorRaw(27, 35, 72);
        glVertex2f(1280, 250);
        glVertex2f(0, 250);
        glEnd();

        // Moon
        setColorRaw(245, 240, 205);
        Circle(1030, 585, 34, 34);


        // clouds
        MovingClouds();


        // buildings
        setColorRaw(27, 39, 66);

        glBegin(GL_QUADS);
            glVertex2f(0, 250);
            glVertex2f(110, 250);
            glVertex2f(110, 355);
            glVertex2f(0, 355);
        glEnd();

        glBegin(GL_QUADS);
            glVertex2f(120, 250);
            glVertex2f(195, 250);
            glVertex2f(195, 325);
            glVertex2f(120, 325);
        glEnd();

        glBegin(GL_QUADS);
            glVertex2f(1080, 250);
            glVertex2f(1170, 250);
            glVertex2f(1170, 365);
            glVertex2f(1080, 365);
        glEnd();

        glBegin(GL_QUADS);
            glVertex2f(1180, 250);
            glVertex2f(1280, 250);
            glVertex2f(1280, 340);
            glVertex2f(1180, 340);
        glEnd();

            // light on building
        setColorRaw(255, 211, 125);
        for (int y = 270; y < 345; y += 24) {
            glBegin(GL_QUADS);
            glVertex2f(18, y);
            glVertex2f(28, y);
            glVertex2f(28, y + 12);
            glVertex2f(18, y + 12);
        glEnd();
            glBegin(GL_QUADS);
            glVertex2f(48, y);
            glVertex2f(58, y);
            glVertex2f(58, y + 12);
            glVertex2f(48, y + 12);
        glEnd();
            glBegin(GL_QUADS);
            glVertex2f(82, y);
            glVertex2f(92, y);
            glVertex2f(92, y + 12);
            glVertex2f(82, y + 12);
        glEnd();

        }
        for (int y = 270; y < 325; y += 24) {
            glBegin(GL_QUADS);
            glVertex2f(135, y);
            glVertex2f(146, y);
            glVertex2f(146, y + 12);
            glVertex2f(135, y + 12);
        glEnd();

            glBegin(GL_QUADS);
            glVertex2f(164, y);
            glVertex2f(175, y);
            glVertex2f(175, y + 12);
            glVertex2f(164, y + 12);
        glEnd();
        }

        for (int y = 270; y < 355; y += 24) {
            glBegin(GL_QUADS);
            glVertex2f(1098, y);
            glVertex2f(1109, y);
            glVertex2f(1109, y + 12);
            glVertex2f(1098, y + 12);
        glEnd();
            glBegin(GL_QUADS);
            glVertex2f(1138, y);
            glVertex2f(1149, y);
            glVertex2f(1149, y + 12);
            glVertex2f(1138, y + 12);
        glEnd();
            glBegin(GL_QUADS);
            glVertex2f(1200, y);
            glVertex2f(1211, y);
            glVertex2f(1211, y + 12);
            glVertex2f(1200, y + 12);
        glEnd();
            glBegin(GL_QUADS);
            glVertex2f(1238, y);
            glVertex2f(1249, y);
            glVertex2f(1249, y + 12);
            glVertex2f(1238, y + 12);
        glEnd();
        }


        return;
    }

    // Daytime sky
    glBegin(GL_QUADS);
    setColorRaw(186, 224, 232);

    glVertex2f(0, 720);
    glVertex2f(1280, 720);

    setColorRaw(225, 242, 238);
    glVertex2f(1280, 250);
    glVertex2f(0, 250);
    glEnd();

    setColorRaw(255, 238, 155);
    Circle(990, 585, 38, 38);

    // Moving clouds
    MovingClouds();


    // building
    setColorRaw(176, 208, 210);
    glBegin(GL_QUADS);
            glVertex2f(0, 250);
            glVertex2f(110, 250);
            glVertex2f(110, 345);
            glVertex2f(0, 345);
        glEnd();
    glBegin(GL_QUADS);
            glVertex2f(120, 250);
            glVertex2f(195, 250);
            glVertex2f(195, 315);
            glVertex2f(120, 315);
        glEnd();
    glBegin(GL_QUADS);
            glVertex2f(1080, 250);
            glVertex2f(1170, 250);
            glVertex2f(1170, 355);
            glVertex2f(1080, 355);
        glEnd();
    glBegin(GL_QUADS);
            glVertex2f(1180, 250);
            glVertex2f(1280, 250);
            glVertex2f(1280, 330);
            glVertex2f(1180, 330);
        glEnd();
}

void GroundAndPaths() {
    if (nightMode){


        // grass sidewalk
        setColorRaw(28, 65, 53);
        glBegin(GL_QUADS);
            glVertex2f(0, 160);
            glVertex2f(1280, 160);
            glVertex2f(1280, 310);
            glVertex2f(0, 310);
        glEnd();

        //sidewalk

        setColorRaw(21, 79, 49);
        glBegin(GL_QUADS);
            glVertex2f(0, 95);
            glVertex2f(1280, 95);
            glVertex2f(1280, 230);
            glVertex2f(0, 230);
        glEnd();

        setColorRaw(91, 99, 101);
        glBegin(GL_QUADS);
            glVertex2f(0, 76);
            glVertex2f(1280, 76);
            glVertex2f(1280, 100);
            glVertex2f(0, 100);
        glEnd();

        setColorRaw(38, 43, 55);
        glBegin(GL_QUADS);
            glVertex2f(0, 0);
            glVertex2f(1280, 0);
            glVertex2f(1280, 76);
            glVertex2f(0, 76);
        glEnd();

        setColorRaw(104, 108, 112);
        glBegin(GL_QUADS);
            glVertex2f(0, 72);
            glVertex2f(1280, 72);
            glVertex2f(1280, 77);
            glVertex2f(0, 77);
        glEnd();

        //  line on the road
        setColorRaw(235, 198, 105, 0.9f);
        for (int x = 20; x < 1280; x += 145) {
            glBegin(GL_QUADS);
            glVertex2f(x, 34);
            glVertex2f(x + 72, 34);
            glVertex2f(x + 72, 38);
            glVertex2f(x, 38);
        glEnd();
        }

        return;
    }

    // Daytime ground
    setColorRaw(156, 208, 134);
    glBegin(GL_QUADS);

            glVertex2f(0, 160);
            glVertex2f(1280, 160);
            glVertex2f(1280, 310);
            glVertex2f(0, 310);
        glEnd();

    setColorRaw(172, 218, 132);
    glBegin(GL_QUADS);
            glVertex2f(0, 95);
            glVertex2f(1280, 95);
            glVertex2f(1280, 230);
            glVertex2f(0, 230);
        glEnd();

    setColorRaw(214, 216, 206);
    glBegin(GL_QUADS);
            glVertex2f(0, 76);
            glVertex2f(1280, 76);
            glVertex2f(1280, 100);
            glVertex2f(0, 100);
        glEnd();

    setColorRaw(152, 160, 168);
    glBegin(GL_QUADS);
            glVertex2f(0, 0);
            glVertex2f(1280, 0);
            glVertex2f(1280, 76);
            glVertex2f(0, 76);
        glEnd();

    setColorRaw(198, 204, 208);
    glBegin(GL_QUADS);
            glVertex2f(0, 72);
            glVertex2f(1280, 72);
            glVertex2f(1280, 78);
            glVertex2f(0, 78);
        glEnd();

    //Line on the road
    setColorRaw(235, 224, 170);
    for (int x = 20; x < 1280; x += 145) {
        glBegin(GL_QUADS);
            glVertex2f(x, 34);
            glVertex2f(x + 72, 34);
            glVertex2f(x + 72, 38);
            glVertex2f(x, 38);
        glEnd();
    }
}

// CAR
void Car(float x, float y, float r, float g, float b){
    glPushMatrix();
    glTranslatef(x, y, 0);

    // Shadow
    if (!nightMode){
    setColorRaw(95, 102, 110, 0.45f);
    Circle(65, 6, 62, 7);
    }

    // Headlight beams
    if (headlightsOn)
    {
        setColorRaw(255, 245, 160, 0.25f);
        glBegin(GL_TRIANGLES);
            glVertex2f(122, 20);
            glVertex2f(122, 39);
            glVertex2f(270, 29);
        glEnd();
    }

    // Body
    setColorRaw(r, g, b);
    glBegin(GL_QUADS);
            glVertex2f(6, 16);
            glVertex2f(124, 16);
            glVertex2f(124, 42);
            glVertex2f(6, 42);
        glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(24, 42);
    glVertex2f(38, 66);
    glVertex2f(90, 66);
    glVertex2f(108, 42);
    glEnd();

    // Windows
    if (nightMode) setColorRaw(255, 219, 133);
    else setColorRaw(186, 228, 240);

    glBegin(GL_QUADS);
            glVertex2f(42, 45);
            glVertex2f(64, 45);
            glVertex2f(64, 62);
            glVertex2f(42, 62);
        glEnd();
    glBegin(GL_QUADS);
            glVertex2f(69, 45);
            glVertex2f(91, 45);
            glVertex2f(91, 62);
            glVertex2f(69, 62);
        glEnd();

    // Triangular headlight lamps
    if (headlightsOn)
    {
        setColorRaw(255, 245, 120);
        glBegin(GL_TRIANGLES);
            // Upper headlight
            glVertex2f(119, 30);
            glVertex2f(119, 39);
            glVertex2f(127, 35);

            // Lower headlight
            glVertex2f(119, 19);
            glVertex2f(119, 28);
            glVertex2f(127, 24);
        glEnd();
    }

    // Wheels
    setColorRaw(48, 52, 58);
    Circle(32, 16, 14, 14);
    Circle(98, 16, 14, 14);
    setColorRaw(215, 220, 225);
    Circle(32, 16, 6, 6);
    Circle(98, 16, 6, 6);

    glPopMatrix();
}


//Ferris wheel
void FerrisWheel()
{
    // A-frame legs
    setColorRaw(115, 145, 172);
    glLineWidth(8.0f);

    glBegin(GL_LINES);
    glVertex2f(412, 435);
    glVertex2f(297, 175);

    glVertex2f(412, 435);
    glVertex2f(527, 175);

    glVertex2f(354, 325);
    glVertex2f(470, 325);
    glEnd();

    float angle = ferrisTime * 0.35f;

    // Outer & inner rims
    setColorRaw(126, 156, 182);

    glLineWidth(7.0f);
    CircleOutline(412, 435, 172);

    glLineWidth(4.0f);
    CircleOutline(412, 435, 172 * 0.78f);

    // Spokes
    int N = 16;
    glLineWidth(2.2f);

    for (int i = 0; i < N; ++i)
    {
        float a = angle + 2.0f * PI * i / N;
        float x = 412 + cosf(a) * 172;
        float y = 435 + sinf(a) * 172;

        setColorRaw(145, 172, 194);
        glBegin(GL_LINES);
        glVertex2f(412, 435);
        glVertex2f(x, y);
        glEnd();
    }

    // Gondolas
    float palette[4][3]={
        {225, 86, 86},
        {92, 152, 214},
        {238, 198, 78},
        {112, 192, 134}
    };

    for (int i = 0; i < N; ++i)
    {
        float a = angle + 2.0f * PI * i / N;
        float gx = 412 + cosf(a) * 172;
        float gy = 435 + sinf(a) * 172;

        int pi = i % 4;

        setColorRaw(palette[pi][0], palette[pi][1], palette[pi][2]);
        glBegin(GL_QUADS);
            glVertex2f(gx - 14, gy - 24);
            glVertex2f(gx + 14, gy - 24);
            glVertex2f(gx + 14, gy - 6);
            glVertex2f(gx - 14, gy - 6);
        glEnd();

        setColorRaw(235, 248, 255);
        glBegin(GL_QUADS);
            glVertex2f(gx - 10, gy - 15);
            glVertex2f(gx + 10, gy - 15);
            glVertex2f(gx + 10, gy - 8);
            glVertex2f(gx - 10, gy - 8);
        glEnd();
    }

    // Decorative lights in night mode
    if (nightMode)
    {
        for (int i = 0; i < 32; ++i)
        {
            float a = 2.0f * PI * i / 32.0f;
            float lx = 412 + cosf(a) * (172 + 2.0f);
            float ly = 435 + sinf(a) * (172 + 2.0f);

            if (i % 3 == 0) setColorRaw(255, 205, 92);
            else if (i % 3 == 1) setColorRaw(105, 210, 255);
            else setColorRaw(255, 130, 120);

            Circle(lx, ly, 4.5f, 4.5f);
        }
    }

    // Hub
    setColorRaw(232, 128, 92);
    Circle(412, 435, 18, 18);
}


struct Vec2 { float x, y; };


// Bezier curve
Vec2 bezierPoint(float t, Vec2 p0, Vec2 p1, Vec2 p2, Vec2 p3)
{
    float u = 1 - t;

    Vec2 p;
    p.x = u*u*u*p0.x + 3*u*u*t*p1.x + 3*u*t*t*p2.x + t*t*t*p3.x;
    p.y = u*u*u*p0.y + 3*u*u*t*p1.y + 3*u*t*t*p2.y + t*t*t*p3.y;

    return p;
}


void RollerCoaster()
{
    vector<Vec2> pts;

    // Bezier  points
    Vec2 curves[3][4] = {
        {{570,260}, {650,500}, {720,520}, {790,330}},
        {{790,330}, {860,140}, {950,150}, {1010,340}},
        {{1010,340}, {1080,520}, {1160,480}, {1260,300}}
    };

    // Generate  track points
    for (int c = 0; c < 3; c++)
    {
        for (int i = 0; i <= 40; i++)
        {
            float t = i / 40.0f;
            pts.push_back(bezierPoint(t,
                curves[c][0], curves[c][1],
                curves[c][2], curves[c][3]));
        }
    }


    // Support pillars using GL_LINES
    setColorRaw(125, 138, 152);
    glLineWidth(3);

    glBegin(GL_LINES);

    for (int i = 5; i < pts.size(); i += 8)
    {
        glVertex2f(pts[i].x, 185);
        glVertex2f(pts[i].x, pts[i].y);

        glVertex2f(pts[i].x, pts[i].y);
        glVertex2f(pts[i].x + 15, 185);
    }

    glEnd();


    // Main track
    setColorRaw(232, 236, 240);
    glLineWidth(7);

    glBegin(GL_LINE_STRIP);

    for (int i = 0; i < pts.size(); i++)
        glVertex2f(pts[i].x, pts[i].y);

    glEnd();


    // Second track rail
    setColorRaw(78, 94, 112);
    glLineWidth(2);

    glBegin(GL_LINE_STRIP);

    for (int i = 0; i < pts.size(); i++)
        glVertex2f(pts[i].x, pts[i].y - 6);

    glEnd();


    //  train
    float pos = fmodf(coasterTime * 18.0f, (float)(pts.size() - 4));

    float carColors[4][3] ={
        {235, 186, 62},
        {226, 98, 76},
        {235, 186, 62},
        {226, 98, 76}
    };

    for (int c = 0; c < 4; c++)
    {
        int idx = (int)pos - c * 6;

        if (idx < 1 || idx >= pts.size() - 1)
            continue;

        Vec2 p = pts[idx];

        float ang = atan2f(
            pts[idx + 1].y - pts[idx - 1].y,
            pts[idx + 1].x - pts[idx - 1].x
        );

        glPushMatrix();

        glTranslatef(p.x, p.y + 8, 0);
        glRotatef(ang * 180.0f / PI, 0, 0, 1);

        // Train body using GL_QUADS
        setColorRaw(carColors[c][0], carColors[c][1], carColors[c][2]);

        glBegin(GL_QUADS);
            glVertex2f(-16, -5);
            glVertex2f(16, -5);
            glVertex2f(16, 12);
            glVertex2f(-16, 12);
        glEnd();

        // Train windows
        setColorRaw(180, 220, 235);

        glBegin(GL_QUADS);
            glVertex2f(-11, 3);
            glVertex2f(-3, 3);
            glVertex2f(-3, 9);
            glVertex2f(-11, 9);

            glVertex2f(3, 3);
            glVertex2f(11, 3);
            glVertex2f(11, 9);
            glVertex2f(3, 9);
        glEnd();

        glPopMatrix();
    }
}


// Draw Drop Tower
void DropTower()
{
    glPushMatrix();

    glTranslatef(142, 210, 0.0f);

    // Tower body
    setColorRaw(218, 178, 96);

    glBegin(GL_QUADS);
        glVertex2f(-14, 0);
        glVertex2f(14, 0);
        glVertex2f(14, 250);
        glVertex2f(-14, 250);
    glEnd();

    // Tower cross lines
    setColorRaw(168, 118, 62);
    glLineWidth(2.0f);

    for (int y = 0; y < 245; y += 22)
    {
        glBegin(GL_LINES);
            glVertex2f(-14, y);
            glVertex2f(14, y + 22);

            glVertex2f(14, y);
            glVertex2f(-14, y + 22);
        glEnd();
    }

    // Tower crown
    setColorRaw(235, 224, 185);

    glBegin(GL_QUADS);
        glVertex2f(-36, 250);
        glVertex2f(36, 250);
        glVertex2f(36, 266);
        glVertex2f(-36, 266);
    glEnd();

    // Roof
    setColorRaw(225, 92, 82);

    glBegin(GL_TRIANGLES);
        glVertex2f(-30, 266);
        glVertex2f(30, 266);
        glVertex2f(0, 298);
    glEnd();

    // Animated carriage
    float h = 55.0f + 135.0f * (0.5f + 0.5f * sinf(dropTime * 1.1f));

    setColorRaw(225, 92, 82);

    glBegin(GL_QUADS);
        glVertex2f(-38, h);
        glVertex2f(38, h);
        glVertex2f(38, h + 18);
        glVertex2f(-38, h + 18);
    glEnd();

    // Passenger seats
    setColorRaw(246, 206, 92);

    for (int i = -30; i <= 30; i += 15)
    {
        glBegin(GL_QUADS);
            glVertex2f(i - 4, h + 18);
            glVertex2f(i + 4, h + 18);
            glVertex2f(i + 4, h + 30);
            glVertex2f(i - 4, h + 30);
        glEnd();
    }

    // Night lights
    if (nightMode)
    {
        setColorRaw(255, 213, 115);

    }

    glPopMatrix();
}
// For banner write
void Text(float x, float y, const char* s) {
    glRasterPos2f(x, y);
    for (const char* p = s; *p; ++p) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *p);
    }
}

// ====DONE===
void Arch()
{
    // Pillars using GL_QUADS
    setColorRaw(232, 146, 98);

    glBegin(GL_QUADS);

        // Left pillar
        glVertex2f(492, 82);
        glVertex2f(534, 82);
        glVertex2f(534, 234);
        glVertex2f(492, 234);

        // Right pillar
        glVertex2f(746, 82);
        glVertex2f(788, 82);
        glVertex2f(788, 234);
        glVertex2f(746, 234);

    glEnd();


    // Top banner
    setColorRaw(242, 186, 94);
    glBegin(GL_QUADS);

        glVertex2f(484, 214);
        glVertex2f(796, 214);
        glVertex2f(796, 250);
        glVertex2f(484, 250);

    glEnd();


    // Flags
    setColorRaw(218, 68, 68);
    glBegin(GL_TRIANGLES);

        // Left flag
        glVertex2f(506, 250);
        glVertex2f(506, 278);
        glVertex2f(536, 264);

        // Right flag
        glVertex2f(764, 250);
        glVertex2f(764, 278);
        glVertex2f(794, 264);

    glEnd();


    // Banner text
    setColorRaw(58, 52, 48);
    Text(565, 226, "AMUSEMENT PARK");
}

void Fence()
{
    // Fence color
    setColorRaw(125, 75, 45);

    // L LOWER RAIL
    glBegin(GL_POLYGON);
        glVertex2f(0, 112);
        glVertex2f(480, 112);
        glVertex2f(480, 120);
        glVertex2f(0, 120);
    glEnd();

    // L UPPER RAIL
    glBegin(GL_POLYGON);
        glVertex2f(0, 132);
        glVertex2f(480, 132);
        glVertex2f(480, 140);
        glVertex2f(0, 140);
    glEnd();

    // R LOWER RAIL
    glBegin(GL_POLYGON);
        glVertex2f(800, 112);
        glVertex2f(1280, 112);
        glVertex2f(1280, 120);
        glVertex2f(800, 120);
    glEnd();

    // R UPPER RAIL
    glBegin(GL_POLYGON);
        glVertex2f(800, 132);
        glVertex2f(1280, 132);
        glVertex2f(1280, 140);
        glVertex2f(800, 140);
    glEnd();


    // LEFT FENCE

    glBegin(GL_POLYGON);
        glVertex2f(7, 108);
        glVertex2f(17, 108);
        glVertex2f(17, 145);
        glVertex2f(12, 153);
        glVertex2f(7, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(47, 108);
        glVertex2f(57, 108);
        glVertex2f(57, 145);
        glVertex2f(52, 153);
        glVertex2f(47, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(87, 108);
        glVertex2f(97, 108);
        glVertex2f(97, 145);
        glVertex2f(92, 153);
        glVertex2f(87, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(127, 108);
        glVertex2f(137, 108);
        glVertex2f(137, 145);
        glVertex2f(132, 153);
        glVertex2f(127, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(167, 108);
        glVertex2f(177, 108);
        glVertex2f(177, 145);
        glVertex2f(172, 153);
        glVertex2f(167, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(207, 108);
        glVertex2f(217, 108);
        glVertex2f(217, 145);
        glVertex2f(212, 153);
        glVertex2f(207, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(247, 108);
        glVertex2f(257, 108);
        glVertex2f(257, 145);
        glVertex2f(252, 153);
        glVertex2f(247, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(287, 108);
        glVertex2f(297, 108);
        glVertex2f(297, 145);
        glVertex2f(292, 153);
        glVertex2f(287, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(327, 108);
        glVertex2f(337, 108);
        glVertex2f(337, 145);
        glVertex2f(332, 153);
        glVertex2f(327, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(367, 108);
        glVertex2f(377, 108);
        glVertex2f(377, 145);
        glVertex2f(372, 153);
        glVertex2f(367, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(407, 108);
        glVertex2f(417, 108);
        glVertex2f(417, 145);
        glVertex2f(412, 153);
        glVertex2f(407, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(447, 108);
        glVertex2f(457, 108);
        glVertex2f(457, 145);
        glVertex2f(452, 153);
        glVertex2f(447, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(467, 108);
        glVertex2f(477, 108);
        glVertex2f(477, 145);
        glVertex2f(472, 153);
        glVertex2f(467, 145);
    glEnd();


    // Right fence
    glBegin(GL_POLYGON);
        glVertex2f(807, 108);
        glVertex2f(817, 108);
        glVertex2f(817, 145);
        glVertex2f(812, 153);
        glVertex2f(807, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(847, 108);
        glVertex2f(857, 108);
        glVertex2f(857, 145);
        glVertex2f(852, 153);
        glVertex2f(847, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(887, 108);
        glVertex2f(897, 108);
        glVertex2f(897, 145);
        glVertex2f(892, 153);
        glVertex2f(887, 145);
    glEnd();
    glBegin(GL_POLYGON);
        glVertex2f(927, 108);
        glVertex2f(937, 108);
        glVertex2f(937, 145);
        glVertex2f(932, 153);
        glVertex2f(927, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(967, 108);
        glVertex2f(977, 108);
        glVertex2f(977, 145);
        glVertex2f(972, 153);
        glVertex2f(967, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(1007, 108);
        glVertex2f(1017, 108);
        glVertex2f(1017, 145);
        glVertex2f(1012, 153);
        glVertex2f(1007, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(1047, 108);
        glVertex2f(1057, 108);
        glVertex2f(1057, 145);
        glVertex2f(1052, 153);
        glVertex2f(1047, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(1087, 108);
        glVertex2f(1097, 108);
        glVertex2f(1097, 145);
        glVertex2f(1092, 153);
        glVertex2f(1087, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(1127, 108);
        glVertex2f(1137, 108);
        glVertex2f(1137, 145);
        glVertex2f(1132, 153);
        glVertex2f(1127, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(1167, 108);
        glVertex2f(1177, 108);
        glVertex2f(1177, 145);
        glVertex2f(1172, 153);
        glVertex2f(1167, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(1207, 108);
        glVertex2f(1217, 108);
        glVertex2f(1217, 145);
        glVertex2f(1212, 153);
        glVertex2f(1207, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(1247, 108);
        glVertex2f(1257, 108);
        glVertex2f(1257, 145);
        glVertex2f(1252, 153);
        glVertex2f(1247, 145);
    glEnd();

    glBegin(GL_POLYGON);
        glVertex2f(1267, 108);
        glVertex2f(1277, 108);
        glVertex2f(1277, 145);
        glVertex2f(1272, 153);
        glVertex2f(1267, 145);
    glEnd();
}

void display(){

    glClear(GL_COLOR_BUFFER_BIT);
    SkyAndCity();

    GroundAndPaths();
    Fence();

    // All Rides
    DropTower();
    FerrisWheel();
    RollerCoaster();

    Arch();



    const float loopLength = 1280.0f + 140.0f; // 140 is car_width

    float car1X = fmodf(carProgress, loopLength) - 140.0f;
    float car2X = fmodf(carProgress + loopLength * 0.5f, loopLength) - 140.0f;

    Car(car1X, 3, 228, 86, 74);
    Car(car2X, 3, 242, 196, 72);

    if (nightMode)
        setColorRaw(245, 245, 225);

    else setColorRaw(35, 55, 65);

    char speedText[80];


    glutSwapBuffers();

}

void timer(int) {
    float dt = 0.02f;  // movement the frame per sec

    gTime += dt;

    // ride  when it is running.
    if (ferrisRunning)
        ferrisTime += dt;

    if (coasterRunning)
        coasterTime += dt;

    if (dropRunning)
        dropTime += dt;

    // Cars
    carProgress += carSpeed * dt;

    const float loopLength = 1280.0f + 140.0f;
    if (carProgress >= loopLength) {
        carProgress = fmodf(carProgress, loopLength);
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

// KEYS
void keyboard(unsigned char key, int, int) {
    // Day and night mode
    if (key == 'n' || key == 'N') {
        nightMode = true;
    }
    else if (key == 'd' || key == 'D') {
        nightMode = false;
    }

    else if (key == 'f' || key == 'F') {
        ferrisRunning = !ferrisRunning;
    }

    else if (key == 'h' || key == 'H') {
        headlightsOn = !headlightsOn;
    }

    else if (key == 'r' || key == 'R') {
        coasterRunning = !coasterRunning;
    }

    else if (key == 'e' || key == 'E') {
        dropRunning = !dropRunning;
    }

    glutPostRedisplay();
}

void FenceSection(float startX, float endX)
{
    // Horizontal lower rail
    setColorRaw(125, 75, 45);

    glBegin(GL_POLYGON);
        glVertex2f(startX, 112);
        glVertex2f(endX, 112);
        glVertex2f(endX, 119);
        glVertex2f(startX, 119);
    glEnd();

    // Horizontal upper rail
    glBegin(GL_POLYGON);
        glVertex2f(startX, 132);
        glVertex2f(endX, 132);
        glVertex2f(endX, 139);
        glVertex2f(startX, 139);
    glEnd();

    // Vertical pointed fence posts
    for (float x = startX; x < endX; x += 32)
    {
        setColorRaw(166, 104, 59);

        glBegin(GL_POLYGON);
            glVertex2f(x, 108);
            glVertex2f(x + 9, 108);
            glVertex2f(x + 9, 145);
            glVertex2f(x + 4.5f, 152);
            glVertex2f(x, 145);
        glEnd();
    }
}



// ====Car Speed control ===== DONE
void specialKeys(int key, int, int){
    if(key == GLUT_KEY_RIGHT){
        carSpeed += 40.0f;

        if(carSpeed > 650.0f) carSpeed = 650.0f;
    }
    else if (key == GLUT_KEY_LEFT){
        carSpeed -= 40.0f;
        if(carSpeed < 50.0f) carSpeed = 50.0f;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowSize(1280, 720);
    glutCreateWindow("Amusement Park");

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, 1280, 0, 720);
    glMatrixMode(GL_MODELVIEW);

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutTimerFunc(16, timer, 0);
    glutMainLoop();
    return 0;
}
