#include <iostream>

struct Vec3 
{
    double x{}, y{}, z{};
};


std::ostream& operator << (std::ostream& os, const Vec3& v);


struct Curve 
{
    virtual ~Curve()                    = default;
    virtual Vec3 point(double t)        const = 0;
    virtual Vec3 derivative(double t)   const = 0;
    virtual std::string name()          const = 0;
};


struct Circle : Curve 
{
    explicit Circle(double r);
    Vec3 point(double t)                const override;
    Vec3 derivative(double t)           const override;
    std::string name()                  const override;
    double radius()                     const;

private:
    double r_{};
};


struct Ellipse : Curve 
{
    Ellipse(double a, double b);
    Vec3 point(double t)                const override;
    Vec3 derivative(double t)           const override;
    std::string name()                  const override;
    double a()                          const;
    double b()                          const;

private:
    double a_{}, b_{};
};


struct Helix : Curve 
{
    Helix(double r, double k);
    Vec3 point(double t)                const override;
    Vec3 derivative(double t)           const override;
    std::string name()                  const override;
    double radius()                     const;

private:
    double r_{}, pitch_{};
};