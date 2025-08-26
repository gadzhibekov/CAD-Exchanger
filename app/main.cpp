#include "../include/curves.h"

#include <omp.h>
#include <memory>
#include <vector>
#include <random>
#include <iomanip>
#include <algorithm>
#include <cmath>

int main() {
    std::cout << std::fixed << std::setprecision(6);

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int>      typeDist(0, 2); 
    std::uniform_int_distribution<int>      countDist(12, 24);
    std::uniform_real_distribution<double>  radiusDist(0.5, 10);
    std::uniform_real_distribution<double>  axisDist(0.5, 12);
    std::uniform_real_distribution<double>  pitchDist(0.5, 10.0);

    const int N = countDist(gen);

    std::vector<std::shared_ptr<Curve>> curves;
    curves.reserve(N);

    for (int i = 0; i < N; ++i) 
    {
        int t = typeDist(gen);
        
        if (t == 0)
        {
            double r = radiusDist(gen);
            curves.emplace_back(std::make_shared<Circle>(r));
        } 
        else if (t == 1)
        {
            double a = axisDist(gen);
            double b = axisDist(gen);
            
            if (std::abs(a - b) < 0.15) 
            {
                b += (b < 11.8 ? 0.2 : -0.2);
            }

            curves.emplace_back(std::make_shared<Ellipse>(a, b));
        } 
        else
        {
            double r        = radiusDist(gen);
            double pitch    = pitchDist(gen);

            curves.emplace_back(std::make_shared<Helix>(r, pitch));
        }
    }

    const double t = M_PI / 4.0;

    std::cout << "Total curves: " << curves.size() << "\n";
    std::cout << "Values at t = PI/4 (" << t << "):\n\n";

    for (size_t i = 0; i < curves.size(); ++i) 
    {
        Vec3 p = curves[i]->point(t);
        Vec3 d = curves[i]->derivative(t);

        std::cout << "["                << std::setw(2) << i    << "] "
                  << curves[i]->name()  << "\t"
                  << "P(t)="            << p            << "  "
                  << "P'(t)="           << d            << "\n";
    }

    std::vector<std::shared_ptr<Circle>> circles;
    circles.reserve(curves.size());

    for (const auto& c : curves) 
    {
        if (auto cc = std::dynamic_pointer_cast<Circle>(c)) 
        {
            circles.push_back(cc);
        }
    }

    std::sort(circles.begin(), circles.end(), [](const std::shared_ptr<Circle>& a, const std::shared_ptr<Circle>& b) 
    {
        return a->radius() < b->radius();
    });

    std::cout << "\nCircles only: " << circles.size() << "\n";

    for (size_t i = 0; i < circles.size(); ++i) 
    {
        std::cout << "Circle[" << i << "] radius = " << circles[i]->radius() << "\n";
    }

    double sumRadii = 0.0;

    #pragma omp parallel for reduction(+:sumRadii)
    for (int i = 0; i < static_cast<int>(circles.size()); ++i) 
    {
        sumRadii += circles[i]->radius();
    }

    std::cout << "\nSum of radii by omp (circles): " << sumRadii << "\n";

    return 0;
}