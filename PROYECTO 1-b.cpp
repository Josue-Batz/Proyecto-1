#include <iostream>
#include <string>   // Para usar la variable 'nombre'
#include <cstdlib>  // Para números aleatorios (rand, srand)
#include <ctime>    // Para inicializar el generador aleatorio (time)
using namespace std;

bool probabilidadDeEvento(int P) {
    return (rand() % 100) < P;
}

int numeroAleatorio(int min, int max) {
    return rand() % (max - min + 1) + min;
}

int perdidaPorcentaje(int valorActual, int porcentaje) {
    return (valorActual * porcentaje) / 100;
}

int generarAleatorio(int min, int max) {
    return rand() % (max - min + 1) + min;
}


int main(){
    srand(time(0));

	string nombre;
	int combustible = 30;
	int oxigeno = 50;
	int suministros = 40;
	int integridad = 100;
	int dia = 1;
	int opcion = 0;

	cout<<"============================================="<<endl;
	cout<<"         BIENVENIDO AL VIAJE ESPACIAL         "<<endl;
	cout<<"============================================="<<endl;
	cout<<"Por favor ingrese su nombre como capitan:  ";
	cin>>nombre;

	while (dia <=10 && combustible >0 && oxigeno >0  && suministros > 0 && integridad >0){

        cout << "=== Dia " << dia << " ===" <<endl;
        cout << "Combustible: " << combustible;
        cout << " | Oxigeno: " << oxigeno;
        cout << " | Suministros: " << suministros;
        cout << " | Integridad: " << integridad << "%\n";

		cout << "\nCapitan " << nombre << ", elija lo que desee hacer en este dia: " <<endl;
        cout << "1. Explorar un Planeta Cercano "<<endl;
        cout << "2. Reparar la Nave "<<endl;
        cout << "3. Enviar Señales "<<endl;
        cout << "4. Rendirse "<<endl;
        cout << "Opcion (1-4): ";

        cin>> opcion;

        if(cin.fail()){
        	cin.clear();
        	cin.ignore(10000, '\n');
        	cout<<"Lo siento, ha ingresado una opción incorrecta, vuelva a ingresar un número válido "<<endl;
        	cout<<endl;
        	continue;
		}

		bool accionRealizada = true;

		switch(opcion){
			case 1: {
				int costoCombustible = 15;

				if(combustible < costoCombustible){
					cout<<"No hay suficiente combustible para explorar (Necesita 15 por lo menos)"<<endl;
					accionRealizada = false;
				} else{
					combustible -= costoCombustible;
					cout<<"Explorando espacio..."<<endl;
					cout<<"Ha gastado 15 unidades de combustible"<<endl;

                    /* Estos son todos los eventos aleatorios que pueden suceder  */
                    if (probabilidadDeEvento(60)) {
                        int ganado = numeroAleatorio(20, 40);
                        oxigeno += ganado;
                        cout << "Se encontraron depositos de Oxigeno. Gana " << ganado << "."<<endl;
                    }
                    if (probabilidadDeEvento(25)) {
                        int ganado = numeroAleatorio(10, 30);
                        combustible += ganado;
                        cout << "Se encontro combustible. Gana " << ganado << "."<<endl;
                    }
                    if (probabilidadDeEvento(50)) {
                        int ganado = numeroAleatorio(30, 100);
                        suministros += ganado;
                        cout << "Se encontraron suministros. Gana " << ganado << "."<<endl;
                    }
                    if (probabilidadDeEvento(25)) {
                        int perdidaPorc = numeroAleatorio(10, 20);
                        int dano = perdidaPorcentaje(integridad, perdidaPorc);
                        integridad -= dano;
                        cout << "Tormenta Electrica. Pierde " << dano << " (" << perdidaPorc << "%) de integridad."<<endl;
                    }
                    if (probabilidadDeEvento(25)) {
                        int perdidaPorc = numeroAleatorio(10, 20);
                        int dano = perdidaPorcentaje(integridad, perdidaPorc);
                        integridad -= dano;
                        cout << "Aterrizaje Forzado. Pierde " << dano << " (" << perdidaPorc << "%) de integridad."<<endl;
                    }
				}
				break;
			}


			case 2:{
				int porcentajeReparar = 0;
				cout<<"Ingrese el porcentaje de reparación de la nave: ";
				cin>>porcentajeReparar;

				if (cin.fail()) {
                    cin.clear();
                    cin.ignore(10000, '\n');
                    cout << "Entrada invalida."<<endl;
                    accionRealizada = false;
                    break;
                }

                int costoReparacion = porcentajeReparar * 10;

                if(porcentajeReparar <= 0){
                	cout<< "Debe ingresar un valor positivo:"<<endl;
                	accionRealizada = false;
				} else if (integridad + porcentajeReparar > 100){
					cout<<"No se puede reparar mas del 100% de la integridad de la nave"<<endl;
					accionRealizada = false;
				} else if(suministros < costoReparacion){
					cout<<"No hay suficientes suministros, necesita " <<costoReparacion<< " (tiene " << suministros<< " suministros."<<endl;
					accionRealizada = false;
				} else{
					integridad += porcentajeReparar;
					suministros -= costoReparacion;
					cout<<"Reparacion exitosa. Se usarion "<<costoReparacion<<" suministros. Integridad actual: "<<integridad<<"%."<<endl;
				}
				break;
			}
			case 3:{
				cout<<"Enviando señales al basto espacio. Ya veremos quien nos responde..."<<endl;
				if(probabilidadDeEvento(50)){
					combustible += 60;
					cout<<"Oh!, alguien ha respondido a nuestro llamado. Ganaste 60 de combustible"<<endl;
				} else{
					int dano = perdidaPorcentaje(integridad, 15);
						integridad -= dano;
						suministros -= 20;
						cout<<"Oh no!!, nos hemos encontrado con piratas, nos han robado "<<dano<<" (15%) de inegridad y 20 suministros"<<endl;
				}
				break;
			}
			case 4:{
				cout<<"Mmmm, al parecer el capitan"<<nombre<<" ha decidido rendirse"<<endl;
				break;
			}
			default: {
				cout:"Ha ingresado una opcion incorrecta, vuelva a ingresar un numero valido";
				break;
			}
		}

		if(opcion == 4){
			break;
		}
		if(!accionRealizada){
			continue;
		}
		if(combustible <= 0 || oxigeno <= 0 ||suministros <= 0 || integridad <= 0){
			break;
		}

		cout<<endl<<"-Oh nooo, llega la noche :/ "<<endl;

		oxigeno -=20;
		suministros -= 30;
		cout<<"Hemos perdido 20 de oxigeno y 30 de suministros!!! "<<endl;

		if(oxigeno <= 0 || suministros <= 0){
			cout<<"El consumo nocturno de nuestros recursos se ha agotado :("<<endl;
			cout<<"Lo siento, perdiste"<<endl;
			break;
		}

		if(probabilidadDeEvento(15)){
			cout<<"Problemas capitan!!, se detectan anomalias..."<<endl;
			int evento = generarAleatorio(0,2);

			switch(evento){
				case 0:{
					oxigeno -=10;
					cout<<"Una tormeta cosmica reduce el oxgeno en 10, que hacemos ahora capitan...?!"<<endl;
					break;
				}
				case 1:{
					if(probabilidadDeEvento(50)){
						combustible += 20;
						cout<<"En hora buena capitan!, nos hemos encontrado con alienigenas amistosos, nos han dado 20 de combustible par la nave"<<endl;
					} else{
						int dano = perdidaPorcentaje(integridad, 10);
						integridad -= dano;
						cout<<"Capitan!, nos hemos topado con alienigenas culeros, nos han dañado la nave y hemos pedido "<<dano<<" (10%) de la integridad de la nave"<<endl;

					}
					break;
				}
				case 2:{
					cout<<"Capitan!, nos enfrentamos contra una ola de meteoritos, que debemos hacer?"<<endl;
					cout<<"1. Maniobrar para poder esquivar todos los meteoritos posibles (aunque eso gaste combustible)"<<endl;
					cout<<"2. Resistir todo lo posible aunque hay alto riesgo de dao para la nave"<<endl;
					int desicion = 0;

					while(desicion != 1 && desicion != 2){
						cout<<"Su decision es: ";
						cin>>desicion;
						if (cin.fail() || (desicion != 1 && desicion != 2)) {
                            cin.clear();
                            cin.ignore(10000, '\n');
                            cout << "Decision invalida. Debe ser 1 o 2."<<endl;;
                            desicion = 0; // con esta linea de codigo hacemos que el bucle se repita indefinidamente hasta que cumpla las condiciones requeridas
                        }
					}
					if (desicion == 1) {
                        // Primera opción
                        int gasto = numeroAleatorio(10, 30);
                        combustible -= gasto;
                        cout << "Maniobra exitosa! Se gastaron " << gasto << " de combustible." << endl;
                    } else {
                        // Segunda opción
                        int perdidaPorc = numeroAleatorio(15, 25);
                        int dano = perdidaPorcentaje(integridad, perdidaPorc);
                        integridad -= dano;
                        cout << "Impacto recibido! Se perdió " << dano << " (" << perdidaPorc << "%) de integridad." << endl;
                    }
					break;
				}
			}

		} else{
			cout<<"La noche transcurre sin problemas, hemos tenido suerte capitan"<<endl;
		}

		dia++;
	}
	cout<<endl;
	cout <<endl<< "========================================"<<endl;;
    cout << "FIN DEL VIAJE ESPACIAL"<<endl;
    cout << "========================================"<<endl;

    if(opcion == 4){
    	cout<<"Se ha rendido capitan, ha sido un viaje complicado, espero que a la proxima todo salga bien";
	} else if(dia>=10){
		cout<<"FELICIDADES!! capitan "<<nombre;
		cout<<endl<<"Hemos llegado a los 10 dias en el espacio, hemos sobrevivido!";
	} else{
		cout<<"Lo siento capitan, hemos perdido"<<endl;
		cout<<"La nave ha fallado debido a: "<<endl;
		if(integridad<= 0){
			cout<<"Destruccion de la nave por mucho dano (integridad en 0)"<<endl;
		}
		if(oxigeno<= 0){
			cout<<"Se nos ha acabado el oxigeno"<<endl;
		}
		if(suministros<= 0){
			cout<<"Nos hemos quedado sin sumnistros, ya no podemos continuar"<<endl;
		}
	}


	cout << "\n--- ESTADO FINAL ---\n";
    cout << "Dias sobrevividos: " << (dia > 10 ? 10 : dia - 1) << endl;
    cout << "Integridad: " << (integridad < 0 ? 0 : integridad) << "%"<<endl;
    cout << "Combustible: " << (combustible < 0 ? 0 : combustible) <<endl;
    cout << "Oxigeno: " << (oxigeno < 0 ? 0 : oxigeno) << "\n";
    cout << "Suministros: " << (suministros < 0 ? 0 : suministros) << endl;

    cout<<"Presione ENTER para salir";
    cin.ignore();
    cin.get();

	return 0;
}
