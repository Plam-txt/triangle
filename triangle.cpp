#include <iostream>
#include <cmath>
#include <string>
#include <stdexcept>

using namespace std;

/*

 the triangle it has valuable you can put in to:
        1. a -> the length of short that length of the side opposite vertex A
        2. b -> the length of long that length of the side opposite vertex B
        3. c -> usually denotes the side opposite vertex/angle C

        4. angle_ab -> the angle that sit in a and b side it can mean an angle C
        5. angle_ac -> the angle that sit in a and c side it can mean an angle B
        6. angle_bc -> the angle that sit in b and c side it can mean an angle A
        
        7. radian_ab , radian_ac and radian_bc -> because the cos func need to compile to radian so i buile alternative way to put type on it


    what function you can use:
        1. find_a() -> find length of a side
        2. find_b() -> find length of b side
        3. find_c() -> find length of c side
        
        4. find_area() -> find the area of this triangle
        5. find_perimeter() -> find the perimeter of this triangle
        6. find_type_triangle() -> find the type of this triangle (avalible only side length)

*/

struct triangle {
private:
    double toRadian(double degrees) const {
        constexpr double PI = 3.14159265358979323846;
        return degrees * (PI / 180.0);
    }

    bool isEqual(double x, double y, double epsilon = 1e-6) const {
        return fabs(x - y) < epsilon;
    }

public:
    double a = 0, b = 0, c = 0;
    double angle_ab = 0, angle_ac = 0, angle_bc = 0;
    double radian_ab = 0, radian_ac = 0, radian_bc = 0;

    double find_a() const {
        if (angle_bc == 0 && radian_bc == 0) {
            throw invalid_argument("length of a requires radian_bc or angle_bc");
        }
        double r_bc = (radian_bc != 0) ? radian_bc : toRadian(angle_bc);
        return sqrt(pow(b, 2) + pow(c, 2) - (2 * b * c * cos(r_bc)));
    }

    double find_b() const {
        if (angle_ac == 0 && radian_ac == 0) {
            throw invalid_argument("length of b requires radian_ac or angle_ac");
        }
        double r_ac = (radian_ac != 0) ? radian_ac : toRadian(angle_ac);
        return sqrt(pow(a, 2) + pow(c, 2) - (2 * a * c * cos(r_ac)));
    }

    double find_c() const {
        if (angle_ab == 0 && radian_ab == 0) {
            throw invalid_argument("length of c requires radian_ab or angle_ab");
        }
        double r_ab = (radian_ab != 0) ? radian_ab : toRadian(angle_ab);
        return sqrt(pow(a, 2) + pow(b, 2) - (2 * a * b * cos(r_ab)));
    }

    double find_area() const {
        double cc = (c == 0) ? find_c() : c;
        double s = (a + b + cc) / 2.0;
        return sqrt(s * (s - a) * (s - b) * (s - cc));
    }

    double find_perimeter() const {
        double aa = (a == 0) ? find_a() : a,
               bb = (b == 0) ? find_b() : b,
               cc = (c == 0) ? find_c() : c; 
        return aa+bb+cc;
    }

    string find_type_triangle() const {
        // Calculate any missing side first
        double aa = (a == 0) ? find_a() : a;
        double bb = (b == 0) ? find_b() : b;
        double cc = (c == 0) ? find_c() : c;

        if (isEqual(aa, bb) && isEqual(bb, cc)) {
            return "Equilateral";
        } else if (isEqual(aa, bb) || isEqual(aa, cc) || isEqual(bb, cc)) {
            return "Isosceles";
        } else {
            return "Scalene";
        }
    }
};

int main() {
    return 0;
}
