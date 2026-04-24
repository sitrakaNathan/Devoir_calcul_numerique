#include "Resolution.h"
#include <iostream>

int main()
{
    double a{0} , b{0} , c{0} , x1{0} , x2{0} , y1{0} , y2{0};
    std::string reponse = "";
    
    Resolution *w = new Resolution();
    w->definition_fonction( &a , &b , &c );
    do{
      std::cout << "Quel methode voulez vous utiliser : \n1) Dichotomie \n2) Newton_Raphson\n=> " << std::ends;
      std::cin >> reponse ;
    }while(reponse != "1" && reponse != "2");
    if ( reponse == "2" )
      w->Newton_Raphson( a , b , c , &x1 , &x2);
    if ( reponse == "1" )
      w->Dichotomie( a , b , c , &x1 , &x2);
    y1 = a * x1 * x1 + b * x1 + c;
    y2 = a * x2 * x2 + b * x2 + c;
    w->trace_courbe(a,b,c,x1,y1,x2,y2);
    std::cout << "a = " << a << " b = " << b << " c = " << c <<  std::endl;
    
    return 0;
}
