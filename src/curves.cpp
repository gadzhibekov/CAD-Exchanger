#include "../include/curves.h"


#include <random>
#include <iomanip>

#include <cmath>

std::ostream& operator<<(std::ostream& os, const Vec3& v) 
{
    os << std::fixed << std::setprecision(6)
       << "(" << v.x << ", " << v.y << ", " << v.z << ")";

    return os;
}


/*
    C(t)  = ( r * cos(t), r * sin(t), 0) 
    C'(t) = (-r * sin(t), r * cos(t), 0)
*/
Circle::Circle(double r) : r_(r) {}
Vec3 Circle::point(double t)        const  
{
    return { r_ * std::cos(t), r_ * std::sin(t), 0.0 };
}
Vec3 Circle::derivative(double t)   const  
{
    return { -r_ * std::sin(t), r_ * std::cos(t), 0.0 };
}
std::string Circle::name()          const { return "Circle"; }
double Circle::radius()             const { return r_; }


/*
    C(t)  = ( a * cos(t), b * sin(t), 0) 
    C'(t) = (-a * sin(t), b * cos(t), 0)
*/
Ellipse::Ellipse(double a, double b) : a_(a), b_(b) {}
Vec3 Ellipse::point(double t)       const  
{
    return { a_ * std::cos(t), b_ * std::sin(t), 0.0 };
}
Vec3 Ellipse::derivative(double t)  const  
{
    return { -a_ * std::sin(t), b_ * std::cos(t), 0.0 };
}
std::string Ellipse::name()         const { return "Ellipse"; }
double Ellipse::a()                 const { return a_; }
double Ellipse::b()                 const { return b_; }


/*
    C(t)  = ( r * cos(t), r * sin(t), (pitch / 2pi) * t) 
    C'(t) = (-r * sin(t), r * cos(t),  pitch / 2pi)
*/
Helix::Helix(double r, double pitch) : r_(r), pitch_(pitch) {}
Vec3 Helix::point(double t)         const  
{
    return { r_ * std::cos(t), r_ * std::sin(t), (pitch_ / (2.0 * M_PI)) * t };
}
Vec3 Helix::derivative(double t)    const  
{
    (void) t;
    return { -r_ * std::sin(t), r_ * std::cos(t), pitch_ / (2.0 * M_PI) };
}
std::string Helix::name()           const { return "Helix"; }
double Helix::radius()              const { return r_; }