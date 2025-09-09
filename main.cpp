// input : width,height;
// AlgoInput :
// - InputPoint/seed;
#include <iostream>
#include <cmath>
#include "Vector2.h"

template <typename T>
void LogType(const char *message, T t)
{
    std::cout << message << t << '\n';
};

struct Point
{
    float x, y;
};

struct LatticePoint
{
    unsigned int x, y;
};

float lerp(float a, float b, float t);

float smoothStep(float t);

// Predefined gradient directions (unit vectors)
static const Vec2 grad2[8] = {
    {1, 0}, {-1, 0}, {0, 1}, {0, -1}, {0.707f, 0.707f}, {-0.707f, 0.707f}, {0.707f, -0.707f}, {-0.707f, -0.707f}};

inline unsigned int
    MyHashPointToIndex(LatticePoint);

inline void MyHashSeedToInput(long int Seed, Point &p_input);
float perlinNoise(Point &p_inpoint, unsigned int, unsigned int);
float dotProduct(Vec2, Vec2);

int main()
{
    int Width, Height;
    long int Seed;

    std::cout << "Input an Integer Width,Height \n";
    std::cin >> Width >> Height;
    std::cout << "Enter a Seed \n";
    std::cin >> Seed;

    Point inputpoint;
    MyHashSeedToInput(Seed, inputpoint);

    inputpoint.x = inputpoint.x - std::floor(inputpoint.x);
    inputpoint.y = inputpoint.y - std::floor(inputpoint.y);
    // so basically 1.2 = 1.2 - 1 = 0.2; and hecne the fractional part the part
    // we care about [0,1] is done;
    // input point check = true!;

    for (unsigned int i = 0; i < Height; i++)
    { // each row is iterated first then 2nd so on...
        for (unsigned int j = 0; j < Width; j++)
        { // j = col,r = row;
            // we have passed in our inputpoint as well as which lattice we're in
            float intensity = perlinNoise(inputpoint, i, j);
            // ^^ this should return in [0,1] not [-1,1]
            std::cout << intensity << ' ';
        }
        std::cout << '\n';
    }
}

float perlinNoise(Point &p_inpoint, unsigned int row, unsigned int col)
{
    // get all 4 corners of the lattice
    // assign the vectors to each one;
    // get the dot product of the vectors and the offset vector
    // lerp the values together

    // the 4 lattice points
    LatticePoint tleft = {row, col};
    LatticePoint tright = {row + 1, col};
    LatticePoint bleft = {row, col - 1};
    LatticePoint bright = {row + 1, col - 1};

    // the 4 gradient vectors
    Vec2 tleftv = grad2[MyHashPointToIndex(tleft)];
    Vec2 trightv = grad2[MyHashPointToIndex(tright)];
    Vec2 bleftv = grad2[MyHashPointToIndex(bleft)];
    Vec2 brightv = grad2[MyHashPointToIndex(bright)];

    // the offset vector here is just of one of the points , we cna just increment/decrement for other lattice pts
    // offset - lattice point = offest vector ;

    Point reloffset_to_lattice = {tleft.x + p_inpoint.x, tleft.y + p_inpoint.y};
    Vec2 offsetvec = {reloffset_to_lattice.x - tleft.x, reloffset_to_lattice.y - tleft.y};

    //  (gradvec . offsetvec) = influence
    //  the 4 influence values
    float tlInfluence = dotProduct(tleftv, offsetvec);
    float trInfluence = dotProduct(trightv, {offsetvec.x - 1, offsetvec.y});
    float blInfluence = dotProduct(bleftv, {offsetvec.x, offsetvec.y - 1});
    float brInfluence = dotProduct(brightv, {offsetvec.x - 1, offsetvec.y - 1});

    // lerp all the values together first tr,tl on the x axis then bl,br on x axis then both results on the y axis
    float smoothX = smoothStep(p_inpoint.x);
    float smoothY = smoothStep(p_inpoint.y);

    float resultTop = lerp(tlInfluence, trInfluence, smoothX);
    float resultBottom = lerp(blInfluence, brInfluence, smoothX);
    float resultY = (lerp(resultTop, resultBottom, smoothY) + 1.0f) / 2.0f;

    return resultY;
}

inline unsigned int MyHashPointToIndex(LatticePoint a)
{ // i know , i know u dont have to thank me for such brilliancy
    // scramble both x and y meaning play aorund with x , y both in ur hash
    unsigned int result = (a.x * 328943781 + a.y * 32898823);
    result = result % 7; // 0-7 so that i dont vectors[25555];
    return result;
}

inline void MyHashSeedToInput(long int Seed, Point &p_input)
{ // point of these hash functions is to just take an input and have an output and be deterministic
    Seed ^= 13298432u;
    Seed += 328923u;
    // woah im so good at hash functions

    p_input.x = Seed / (float)23422.0f;
    Seed ^= 76451032u;
    Seed += 989437531u;

    p_input.y = Seed / (float)78540.0f;
}

float dotProduct(Vec2 a, Vec2 b)
{
    return ((a.x * b.x) + (a.y * b.y));
}

float lerp(float a, float b, float t)
{
    return a + ((b - a) * t);
}

float smoothStep(float t)
{ // t^3(t(6t - 15) + 10); this functions here because lerp doesnt result in naturalness
    return t * t * t * (t * ((6 * t) - 15) + 10);
}