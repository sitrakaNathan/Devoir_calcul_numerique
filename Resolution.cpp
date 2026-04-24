#include "Resolution.h"
#include <iostream>
#include <cmath>
#include <string>
#include <vector>
#include <cstdio>

Resolution::Resolution()
{
}

Resolution::~Resolution()
{
}

void Resolution::definition_fonction(double *a , double *b , double *c){
  std::string partie = "" , nombre = "";
  int nbr{1};
  char signe;
  bool pris{false};
  
  std::cout << "Entrer la fonction polynomial du second degré à etudier ( ex : 1x^2 + 2x - 3 )" << std::endl;
  std::getline(std::cin , fonction) ;
  
  for ( int i = 0 ; i < int(fonction.length()) ; i++ ){

    if ( i == int(fonction.length()) - 1 )
      partie += fonction[i];
//condition de fin de saisie de chaque partie

    if ( fonction[i] == '+' || fonction[i] == '-' || fonction[i] == '/' || fonction[i] == '*' || i == int(fonction.length()) - 1) {
    
      for ( int j = 0 ; j < int(partie.length()) ; j++ ){
      
        if( isdigit(partie[j]) || partie[j] == '.' )
          nombre += partie[j];
          
        else if ( partie[j] == 'x'){
          if ( signe == '-' )
            nbr = -1;
          else 
            nbr = 1; 
          
          if( partie[j+1] == '^' && partie[j+2] == '2' )
            *a = *a + (std::stod(nombre) * nbr);
          else if( partie[j+1] == ' ' || j == int(partie.length()) - 1 )
            *b = *b + (std::stod(nombre) * nbr);
          else if ( partie[j+1] == '^' )
            continue;
          else{
            std::cout << "Erreur de saisie de la fonction . le caractere " << partie[j+1] << " ne peut etre inclu" << std::endl;
            exit (0);
          }
          pris = true;
          break;
        }
        
        else if ( partie[j] == ' ' )
          continue;
        
        else{
          std::cout << "Erreur de saisie de la fonction . le caractere " << partie[j] << " ne peut etre inclu" << std::endl;
          exit (0);
        }
      }
      if ( pris == false ){
        if ( signe == '-' )
          nbr = -1;
        else 
          nbr = 1;
        *c = *c + (std::stod(nombre) * nbr);
      }
      nombre = "";
      partie = "";
      pris = false;
      signe = fonction[i];
      continue;
    }
    partie += fonction[i] ;
  }
}

bool Resolution::existance_solution(double a , double b , double c ){
    int f_max {0} , f_min{0} ;
    double deltat{0} ;
    
    if ( a == 0 ){
      std::cout << "la valeur de a ne doit pas etre nul\n" << std::endl;
      exit (0);
    }
    deltat = (b*b) - 4*a*c;
    if ( deltat < 0 ){
      std::cout << "L'equation " << a << "x²+" << b << "x+" << c << " = 0 n'a pas de solution " << std::endl;
      exit (0);
    }
    std::cout << "Entrer le minimum dans l intervalle : " << std::ends;
    std::cin >> min;
    std::cout << "Entrer le maximum dans l intervalle : " << std::ends;
    std::cin >> max;
    f_max = a * (max*max) + b * (max) + c;
    f_min =  a * (min*min) + b * (min) + c;
    std::cout << "f_max = " << f_max << " et f_min = " << f_min << std::endl;
    if( (f_max * f_min) < 0 ){
        std::cout << "la solution est bien dans l intervalle ] " << min << " ; " << max << " [ " << std::endl;
        return true;
    }
    else{
        std::cout << "la solution n' est pas dans l intervalle ] " << min << " ; " << max << " [ " << std::endl;
        return false;
    }
}

void Resolution::Dichotomie( double a , double b , double c , double* x1 , double* x2){
    double milieu{0} , E{0} , delta{0} , choix{100} ;
    std::string reponse = "";
    retour:
    if( Resolution::existance_solution( a , b , c ) == true ){
        delta = (b*b) - 4*a*c;
        *x1 = (- b - sqrt(delta)) / (2*a);
        *x2 = (- b + sqrt(delta)) / (2*a);
        std::cout << "x1 = " << *x1 << " et x2 = " << *x2 << std::endl;
        do{
          std::cout << "Quel solution voulez vous appliquer la Dichotomie (choisir 1 ou 2) : \n1) x1 \n2) x2 \n=> " << std::ends;
          std::cin >> reponse;
          if ( reponse == "1" )
            choix = *x1;
          else if ( reponse == "2" )
            choix = *x2;
          else{
            continue;
          }
          if ( min < choix && choix < max )
            break;
          else
            std::cout << "la solution " << choix << " n'est pas dans l' intervalle" << std::endl;
        }while( true );
        
        
        std::cout << "On va maintenant chercher l intervalle [ a , b ] qui respectera le theoreme | b - a | < E " << std::endl;
        std::cout << "Entrer la valeur de E : " << std::ends;
        std::cin >> E;
        
        
        while( fabs( max - min ) >= E ){
          milieu = min + ( (max-min) / 2 );
          if( (a * (milieu*milieu) + b * (milieu) + c) > 0 )
            max = milieu;
          else
            min = milieu;
        }
        std::cout << "l intervalle est [ " << max << " ; " << min << " ]" <<  std::endl;
    }
    else{
        goto retour;
    }
}

void Resolution::Newton_Raphson( double a , double b , double c , double* x1 , double* x2){
        double E{0} , delta{0} , choix{100} , x_av{0} , x_ap{0} , fx_av{0} , fpx_av{0};
        std::string reponse = "";
        retour:
        if( Resolution::existance_solution( a , b , c ) == true ){
        delta = (b*b) - 4*a*c;
        *x1 = (- b - sqrt(delta)) / (2*a);
        *x2 = (- b + sqrt(delta)) / (2*a);
        std::cout << "x1 = " << *x1 << " et x2 = " << *x2 << std::endl;
        do{
          std::cout << "Quel solution voulez vous appliquer la methode de Newton_Raphson (choisir 1 ou 2) : \n1) x1 \n2) x2 \n=> " << std::ends;
          std::cin >> reponse;
          if ( reponse == "1" )
            choix = *x1;
          else if ( reponse == "2" )
            choix = *x2;
          else{
            continue;
          }
          if ( min < choix && choix < max )
            break;
          else
            std::cout << "la solution " << choix << " n'est pas dans l' intervalle" << std::endl;
        }while( true );   
        
        std::cout << "On va maintenant saisir de E tel que | x(n+1) - x(n) | < E " << std::endl;
        std::cout << "Entrer la valeur de E : " << std::ends;
        std::cin >> E;
        std::cout << "Entrer la valeur de x0 : " << std::ends;
        std::cin >> x_av;
        fx_av = a * x_av * x_av + b * x_av + c;
        fpx_av = 2 * x_av * a + b;
        x_ap = x_av - ( fx_av / fpx_av );
        while ( fabs( x_ap - x_av ) >= E ){
          x_av = x_ap;
          fx_av = a * x_av * x_av + b * x_av + c;
          fpx_av = 2 * x_av * a + b;
          x_ap = x_av - ( fx_av / fpx_av );
        }
        std::cout << "La valeur finale est x = " << x_ap << std::endl;
      }
      else{
        goto retour;
      }
}



void Resolution::trace_courbe( double a , double b , double c , double x1 , double y1 , double x2 , double y2){


  FILE* gnuplotPipe = popen("gnuplot -persist", "w");
  
  if (!gnuplotPipe) {
        std::cerr << "Erreur: Gnuplot n'est pas installé ou inaccessible." << std::endl;
        return;
    }
    
    fprintf(gnuplotPipe, "set title 'Courbe avec point saisi'\n");
    fprintf(gnuplotPipe, "set grid\n");
    
    fprintf(gnuplotPipe, "plot [-10:10]  %lf*x**2 + %lf*x + %lf with lines title 'f(x) = %.1lfx²+%.1lfx+%.1lf', ",a,b,c,a,b,c);
    fprintf(gnuplotPipe, "0 with lines title 'y = 0', ");
    fprintf(gnuplotPipe, "'-' with points pt 7 ps 2 lc rgb 'red' title 'solutions f(x) = 0'\n");
    fprintf(gnuplotPipe, "%f %f\n", x1, y1);
    fprintf(gnuplotPipe, "%f %f\n", x2, y2);
    
    pclose(gnuplotPipe);

    std::cout << "Graphe généré." << std::endl;

}
