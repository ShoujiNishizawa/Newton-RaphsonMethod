#include <iostream>
#include <cmath>


/*
*	A função, derivada da função e critério de parada podem ser alterados.
*/
double funcao(double x);

double derivadaFuncao(double x);

double NewtonRaphson(double x);

bool criterioParada(double x, int precisao);



/*
* Os valores de entrada definidos são: 
* -x0 (valor inicial)
* -precisão mínima (precisa ser negativo)
* -interações (Em caso de divergência do método)
*/
int main() {

	int i = 0;
	double xn;
	int precisao, interacoes;
	bool valorSuficiente = false;

	std::cout << "Qual o valor do x inicial?\n->";
	std::cin >> xn;
	std::cout << "\nQuantas casas de precisao serao utilizadas?\n->";
	std::cin >> precisao;
	std::cout << "\nQual a quantidade maxima de interacoes?\n->";
	std::cin >> interacoes;

	do {
		double xAnterior = xn;
		xn = NewtonRaphson(xn);

		std::cout <<"Valor de x" << (i+1) <<": " << xn;
		std::cout <<" Valor de f(x): " << funcao(xn) << std::endl;

		valorSuficiente = criterioParada(funcao(xn), precisao);

		i++;

	} while (i < interacoes && valorSuficiente == false);
}



/* Função na qual vai retornar o valor de f(x) como um double.
*|----------------------------|
*|                            |
*|     f(x) = x^5 - 26        |
*|                            |
*|----------------------------|
*/
double funcao(double x) {
	return pow(x, 5) - 26;
}



/* Derivada da função f(x), ela retorna o valor de x ao utilizar a fórmula f'(x).
*|-------------------|
*|                   |
*|    f(x) = 5x^4    |
*|                   |
*|-------------------|
*/
double derivadaFuncao(double x) {
	return 5 * pow(x, 4);
}



/*
* A função para aproximar o valor de x para uma raíz é utilizado como:
* |-------------------------------------|
* |                                     |
* |                      f(xN)          |
* |		f(xN+1) = xN - ----------       |
* |                      f'(xN)         |
* |                                     |
* |-------------------------------------|
*/
double NewtonRaphson(double x) {
	return x - (funcao(x) / derivadaFuncao(x));
}



/*
* O critério de parada caso o valor obtido pela f(x) seja suficiente perante a precisão
* |-----------------------------|
* |                             |
* |     f(x) <= 10^(-precisão)  |
* |                             |
* |-----------------------------|
*/
bool criterioParada(double fX, int precisao) {
	if (abs(fX) > pow(10, -precisao)) {
		return false;
	}
	return true;
}