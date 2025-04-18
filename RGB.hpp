#include <vector>

struct RGB{
        unsigned char r;
        unsigned char g;
        unsigned char b;

        RGB(unsigned char red, unsigned char blue, unsigned char green) : r(red), b(blue), g(green){}

        static RGB red()   { return RGB(255, 0, 0); }
        static RGB green() { return RGB(0, 255, 0); }
        static RGB blue()  { return RGB(0, 0, 255); }
        static RGB white() { return RGB(255, 255, 255); }
        static RGB black() { return RGB(0, 0, 0); }
};