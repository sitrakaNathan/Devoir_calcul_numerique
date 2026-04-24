#ifndef Resolution_H
#define Resolution_H
#include <string>
#include <vector>

class Resolution
{

public:
    Resolution();
    ~Resolution();
    void Dichotomie( double a , double b , double c , double* x1 , double* x2);
    void Newton_Raphson( double a , double b , double c , double* x1 , double* x2);
    bool existance_solution(double a , double b , double c );
    void definition_fonction(double *a , double *b , double *c);
    void trace_courbe( double a , double b , double c , double x1 , double y1 , double x2 , double y2 );
private:
    double min{0};
    double max{0};
    std::string fonction = "";
    int constant_total [10] = {};
    int constant_sans_x [10] = {};
};
#endif 
