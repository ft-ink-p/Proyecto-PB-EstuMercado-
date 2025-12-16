#include <iostream>  //Elaborado por:   
#include <vector>    //Juan Primera 6902510051 
#include <stdlib.h>  //Erick Rhenals 6902510053
#include <fstream>   //Aaron Hernandez 6902510046
#include <string>    //Jose Monterrosa 6902510006
using namespace std;
//Lista de las sctuct del proyecto :>

struct Compra {
    int dia;
    int mes; 
    int anio;
    char nombreProducto[50];  
    double valor;
    int cedulaEstudiante;
};
struct Producto { //para case 2
	int codigo;
	char nombreproducto[50];
	double precio;
	int cantidadstock;
};
struct Estudiante { //para case 1
   int cedula;
   char nombre[50];
   int grado;
   int saldo = 5000;
};

void registrar_estudiante(vector<Estudiante>&estudiantes) {
    string op;
    do {
        system("cls");
        cout << "-- REGISTRAR ESTUDIANTE --" << endl;
        
        Estudiante nuevo;
        bool cedulaDuplicada; //Usaremos Esto como un tipo de "auxiliar"
        
        do {
            cedulaDuplicada = false;
            cout << "Cedula: "; cin >> nuevo.cedula;
            //Como usamos vectores solo recorremos si se encuentra primero en nuestra lista antes de agregarlo a bin
            for (int i = 0; i < estudiantes.size(); i++) {
            	
                if (estudiantes[i].cedula == nuevo.cedula) { //lo busca en el vector
                    cout << "ERROR: Ya existe un estudiante con esta cedula!" << endl;
                    cedulaDuplicada = true; //el auxiliar 
                    break; //break necesario para salir del bucle
                }   
            }            
        } while (cedulaDuplicada); //miestras la cedula sea verdadera se seguira preguntando 
        cin.ignore();
        // Nombre con getline recordemos el 50  por el char
        cout << "Nombre completo: "; cin.getline(nuevo.nombre, 50);
        //importante con tolower: porque diferente de '\0', en ascci es el caracter de nulo
        //osea mientras siga habiendo algo se seguira haciendo :>
        for(int i=0; nuevo.nombre[i] != '\0'; i++){
        	nuevo.nombre[i] = tolower(nuevo.nombre[i]); 
        }
        //Grado :)
        cout << "Grado: "; cin >> nuevo.grado;
        //Saldo
        do {
            cout << "Saldo inicial (minimo $5000): "; cin >> nuevo.saldo;
            if (nuevo.saldo < 5000) {
                cout << "ERROR: El saldo minimo es $5000 -_-" << endl;
            } else {
                break;
            }
        } while (true); 
        // Agregar al vector
        estudiantes.push_back(nuevo);
        //aclaracion importente:
        /*
		Consideramos que la forma mas sencilla es ante todo validar valores debido a que si queremos borrar elementos directamente
		seria mayor dificculatad si es desde el archivo, para esto los vectores nos quitan tiempo extra (eso si mas consumo)
		*/
        // Guardar en archivo binario,
        ofstream archivo("estudiantes.dat", ios::binary | ios::app); //app para mantener agregado y binary
        if (archivo.is_open()) {
        	// convertimos la direcion de "nuevo" en puntero char, convertir "estudiante" en bites
            archivo.write(reinterpret_cast<const char*>(&nuevo), sizeof(Estudiante));
            archivo.close();
            cout << "\n Estudiante registrado y guardado exitosamente!" << endl;
        } else {
            cout << "Error: No se pudo guardar en el archivo" << endl;
        }
        cout << "\n¿Desea registrar otro estudiante? (s/n): "; cin >> op;
        cin.ignore(); // Limpiar para la siguiente iteración 
    } while (op == "S" || op == "s");
}

/*
IMPORTANTE: al momento de usar vectores con archivos dat o de texto tenemos que tener algo importe y es cargar la lista en el compilador
lo que hace es cargar la lista de estudiantes guardados, esto nos sirve para los caso donde se modifique la informacion
*/

//===================CARGAR ESTUDIANTES============================

void cargar_estudiantes(vector<Estudiante>& estudiantes) {
    ifstream archivo("estudiantes.dat", ios::binary); //abrimos 
    
    if (archivo.is_open()) {
        Estudiante auxiliar; //para guardalos
        while (archivo.read(reinterpret_cast<char*>(&auxiliar), sizeof(Estudiante))) {
            estudiantes.push_back(auxiliar);  // se guarda en la lista  
        }
        archivo.close();
    }
}

//============================AGREGAR PRODUCTO=====================================
void agregar_producto(vector<Producto>& productos) {
    char op;
    do {
        system("cls");
        cout << "-- AGREGAR PRODUCTO AL INVENTARIO --" << endl;
        
        Producto nuevo;
        bool codigoDuplicado;
        
        do {
            codigoDuplicado = false;
            cout << "Codigo del producto (numero): ";cin >> nuevo.codigo;
            cin.ignore(); 
            
            for (int i = 0; i < productos.size(); i++) {
                if (productos[i].codigo == nuevo.codigo) { //buscaamos si ya existe ese code
                    cout << "ERROR: Ya existe un producto con este codigo!" << endl;
                    codigoDuplicado = true;
                    break;
                }
            }
        } while (codigoDuplicado);
        
        cout << "Nombre del producto: ";cin.getline(nuevo.nombreproducto, 50);
        cout << "Precio: "; cin>>nuevo.precio;
        cout << "Cantidad en stock: "; cin>>nuevo.cantidadstock;
        cin.ignore(); 
        productos.push_back(nuevo);
        ofstream archivo("productos.dat", ios::binary | ios::app);
        if (archivo.is_open()) {
            archivo.write(reinterpret_cast<const char*>(&nuevo), sizeof(Producto));
            archivo.close();
            cout << "\n? Producto agregado exitosamente!" << endl;
        }
        cout << "\n¿Desea agregar otro producto? (s/n): "; cin >> op;
        cin.ignore();
    } while (op == 'S' || op == 's');
}

//===================================CARGAR PRODUCTOS===================
//cargar producto
void cargar_productos(vector<Producto>& productos) {  
    ifstream archivo("productos.dat", ios::binary);
    if (archivo.is_open()) {
        Producto auxiliar;
        while (archivo.read(reinterpret_cast<char*>(&auxiliar), sizeof(Producto))) {
            productos.push_back(auxiliar);
        }
        archivo.close();
    }
}
//==================================REALIZAR COMPRA============================
// tenemos que llamar a los 2 vectores de datos que ya hemos llenado
void realizar_compra(vector<Estudiante> &estudiantes, vector<Producto> &productos) {
	
    system("cls");
    cout << "-- REALIZAR COMPRA --" << endl;
    
    int cedula, codigo;
    
    cout << "Cedula del estudiante: "; cin >> cedula;
    
    bool estudianteEncontrado = false;
    int posEstudiante; //esto aqui sera  muy importante
    for (int i = 0; i < estudiantes.size(); i++) {
        if (estudiantes[i].cedula == cedula) {
            estudianteEncontrado = true;
            posEstudiante = i; //necesitamos un "posicionador"
            break;
        }
    }
    if (!estudianteEncontrado) {
        cout << "ERROR: No existe estudiante con esa cedula!" << endl;
        system("pause");
        return;
    }
    //===========================================================//
    cout << "Codigo del producto: "; cin >> codigo;
    bool productoEncontrado = false;
    int posProducto;
    for (int i = 0; i < productos.size(); i++) {
        if (productos[i].codigo == codigo) { //lo mismo que el anterios :>
            productoEncontrado = true;
            posProducto = i;
            break;
        }
    }
    if (!productoEncontrado) {	
        cout << "ERROR: No existe producto con ese codigo!" << endl;
        system("pause");
        return;
    }
    //Que es esto???
    /*
	basicamente si el producto que elegimos ingresara a la posicion que ya encontramos
	y si esta es igual a 0 o menos es que no esta en stock :>
	*/
    if (productos[posProducto].cantidadstock <= 0) {
        cout << "ERROR: Producto agotado!" << endl;
        system("pause");
        return;
    }
    //otra  validacion necesaria :(
    /*
	esta es mucho mas interesante pero es mas logica demos un ejemplo 
	no vas a compar una six pack de cor#nas de 20k si tu tienes 2k 
	:'( 
	*/
    if (estudiantes[posEstudiante].saldo < productos[posProducto].precio) {
        cout << "ERROR: Saldo insuficiente!" << endl;
        cout << "Saldo actual: $" << estudiantes[posEstudiante].saldo << endl; //bueno tambien para mostrar el saldo usamos de nuevo el pos
        cout << "Precio producto: $" << productos[posProducto].precio << endl;//pos otra vez :-)
        system("pause");
        return;
    }
    //===========================================//
    Compra c1;
    bool fechaValida = false;
    do {
        cout << "\nIngrese la fecha de compra (DD MM AAAA)" << endl;
        cout << "Dia: "; cin >>c1.dia ;
        cout << "Mes: "; cin >>c1.mes ;
        cout << "Ano: "; cin >>c1.anio ;
        if (c1.dia > 0 && c1.mes > 0 && c1.anio > 0) { //no vas a poner negativos
		 
            if (c1.mes <= 12 && c1.dia <= 31) { //validemos dia y mes
                fechaValida = true;
                
            } else {
                cout << "ERROR: Fecha fuera de rango logico ." << endl;
            }
        } else {
            cout << "ERROR: El dia, mes y ano deben ser numeros positivos." << endl;
        }
    } while (!fechaValida); 
    
    //vamos a pasar los valores directamente de nuestra struct
    c1.valor = productos[posProducto].precio; // desde la scturc producto posicion y precio
    c1.cedulaEstudiante = cedula; // como ya debimos haber validado la cedula es simple
    
    // con el nombre 
    for (int i = 0; i < 50; i++) { //recordar que es un char
    c1.nombreProducto[i] = productos[posProducto].nombreproducto[i]; //pasamos a nuestro char en la posicion q ya sacamos :=/
    }
    c1.nombreProducto[49] = '\0';  // Última posición siempre '\0' (para evitar fallos)

    ofstream archivoCompras("compras.dat", ios::binary | ios::app);
    
    if (archivoCompras.is_open()) {
    	
        archivoCompras.write(reinterpret_cast<const char*>(&c1), sizeof(Compra));
        archivoCompras.close();
    }
    
    //Actualizadores
    //Le resta el precio del producto al saldo del estudiante
    estudiantes[posEstudiante].saldo -= productos[posProducto].precio;
    productos[posProducto].cantidadstock--;  // disminuye el stock del producto en 1 unidad
    
    //actualizar sus respectivos datos en binario
    ofstream archivoEstudiante("estudiantes.dat", ios::binary | ios::out);
    
    for (int i = 0; i < estudiantes.size(); i++) { //aplicacion inportante actualizar al numero de estudiantes
        archivoEstudiante.write(reinterpret_cast<const char*>(&estudiantes[i]), sizeof(Estudiante));
    }
    archivoEstudiante.close();
    ofstream archivoProducto("productos.dat", ios::binary | ios::out);
    for (int i = 0; i < productos.size(); i++) { //con el cost char ya no es un puntero ahora un caracter
        archivoProducto.write(reinterpret_cast<const char*>(&productos[i]), sizeof(Producto));
    }
    archivoProducto.close();   
    
    cout << "\n? Compra realizada exitosamente!" << endl;
    cout << "Producto: " << productos[posProducto].nombreproducto << endl;
    cout << "Nuevo saldo: $" << estudiantes[posEstudiante].saldo << endl;
    system("pause");
}
//===================RECARGAR SALDO=====================
void recargar_saldo(vector<Estudiante>& estudiantes) {
    system("cls");
    cout << "-- RECARGAR SALDO DE ESTUDIANTE --" << endl;

    int cedula_buscar;
    cout << "Cedula del estudiante: "; 
    cin >> cedula_buscar;

    bool encontrado = false;
    int posEst;
    // Buscar el estudiante
    for (int i = 0; i < estudiantes.size(); i++) {
        if (estudiantes[i].cedula == cedula_buscar) {
            encontrado = true;
            posEst = i;
            break;
        }
    }
    // Si NO existe
    if (!encontrado) {
        cout << "ERROR! No existe un estudiante con esa cedula!" << endl;
        return;
    }
    cout << "Estudiante: " << estudiantes[posEst].nombre << endl;

    int recarga = 0;
    // Pedir el monto
    do {
        cout << "\nMonto a recargar: $";
        cin >> recarga;

        if (recarga <= 0) {
            cout << "Cantidad no valida!" << endl;
        }

    } while (recarga <= 0);

    // Aplicar recarga
    estudiantes[posEst].saldo += recarga;

    // ---- Guardar cambios en archivo binario (reescritura completa) ----
    ofstream archivo("estudiantes.dat", ios::binary | ios::out);
    
    if (archivo.is_open()) {
    	
        for (int i = 0; i < estudiantes.size(); i++) {
        	
            archivo.write(reinterpret_cast<const char*>(&estudiantes[i]), sizeof(Estudiante));
        }
        archivo.close();
        
    } else {	
        cout << "ERROR: No se pudo actualizar el archivo de estudiantes" << endl;
        return;
    }

    cout << "\n Recarga realizada exitosamente!" << endl;
    
}

void consultar_estudiante(vector<Estudiante> &estudiantes, vector<Producto> &productos){
    system("cls");	
	int cedula_buscar;
	cout<<"Cedula del estudiante: "; cin >> cedula_buscar;

    bool encontrado = false;
    int posEstudiante;

    // Buscar el estudiante
    for (int i = 0; i < estudiantes.size(); i++) {
        if (estudiantes[i].cedula == cedula_buscar) {
            encontrado = true;
            posEstudiante = i;
            break;
        }
    }
    
	if (!encontrado) {
        cout << "ERROR! No existe un estudiante con esa cedula!" << endl;
        return;
    }
    
    cout<<"Nombre: "<<estudiantes[posEstudiante].nombre<<endl;
    cout<<"Grado: "<<estudiantes[posEstudiante].grado<<endl;
    cout<<"Saldo: "<<estudiantes[posEstudiante].saldo<<endl;
    cout<<"Compras realizadas: \n";
    
    vector<Compra>compras;
    Compra c;
	ifstream archivo("compras.dat", ios::binary);
	if(archivo.is_open()){
		while(archivo.read(reinterpret_cast<char*> (&c), sizeof(Compra)) ) {
		compras.push_back(c);
	}
      archivo.close();
	}    
    int contador=1;
    
    for (int i = 0; i < compras.size(); i++) {
        if (compras[i].cedulaEstudiante == cedula_buscar) {
            
            cout<<contador<<")"<<endl;
            contador++;
            cout<<"Dia: "<<compras[i].dia<<endl;
            cout<<"Mes: "<<compras[i].mes<<endl;
            cout<<"Anio: "<<compras[i].anio<<endl;
            cout<<"Nombre del producto: "<<compras[i].nombreProducto<<endl;
            cout<<"Valor del producto: "<<compras[i].valor<<endl;
            
        }
    }
}

void eliminarestudiante(vector<Estudiante>&estudiantes){
	system("cls");
	cout << "-- ELIMINAR ESTUDIANTE --" << endl;
	Estudiante est;
	int cedula_buscar;
	cout<<"Cedula del estudiante: "; cin >> cedula_buscar;

    bool encontrado = false;
    int posEstudiante;

    // Buscar el estudiante  reciclemos codigo bro ;>
    for (int i = 0; i < estudiantes.size(); i++) {
        if (estudiantes[i].cedula == cedula_buscar) {
            encontrado = true;
            posEstudiante = i;
            break;
        }
    }
    
	if (!encontrado) {
        cout << "ERROR! No existe un estudiante con esa cedula!" << endl;
        return;
    }
    //Tenemos que  llamar tanto el vector de compra y la struct 
    vector<Compra> compras;
    Compra validarcompra;
    ifstream archivo("compras.dat",ios::binary);
    if(archivo.is_open()){
    	while(archivo.read(reinterpret_cast<char*>(&validarcompra), sizeof(Compra) ) ){
    		compras.push_back(validarcompra); //vamos a dejar  en este vector la info que hay en validarcompras
    	}
    	archivo.close();
    }
    
    bool tienedeuda=false;
    for(int i=0 ; i<compras.size(); i++){
    	if(compras[i].cedulaEstudiante == cedula_buscar){
    		tienedeuda=true;
    		break;
    	}
    }
    
    if(tienedeuda){
        cout << "ERROR: El estudiante tiene compras registradas y NO puede ser eliminado :( !" << endl;
        return;
    }
    
    cout << "\nEstudiante a eliminar:" << endl;
    cout << "Nombre: " << estudiantes[posEstudiante].nombre << endl;
    cout << "Cedula: " << estudiantes[posEstudiante].cedula << endl;
    cout << "Grado: " << estudiantes[posEstudiante].grado << endl;
    cout << "Saldo: $" << estudiantes[posEstudiante].saldo << endl;
    
    cout << "====Estudiante eliminado de la lista :)====";
    estudiantes.erase(estudiantes.begin() + posEstudiante); //eliminamos el vector
    
    ofstream archivocompra("estudiantes.dat", ios::binary | ios::out); //llamamos para volver a reincribir :<
    if (archivocompra.is_open()){
        for (int i = 0; i < estudiantes.size(); i++){ //recorremos la lista y dejamos en el archivo bin 
            archivocompra.write(reinterpret_cast<const char*>(&estudiantes[i]), sizeof(Estudiante));
        }
        archivocompra.close();
        cout << "\nEstudiante eliminado exitosamente!" << endl;
    } else {
        cout << "ERROR: No se pudo actualizar el archivo" << endl;
    }
    system("pause");
}

int main() {
	
	int opcion;
	//llamamos los vectores
	vector<Estudiante> estudiantes;
	vector<Producto> productos; 
	// Limpia el vector
	estudiantes.clear();    
	productos.clear();      
	//se carga siempre que se compile :<
	cargar_estudiantes(estudiantes);
    cargar_productos(productos); 

	do{
	    cout<< "====MENU DE ESTUMERCADO======\n";
		cout << "1. Registrar estudiante \n2. Agregar producto al inventario \n3. Realizar compra\n4. Recargar saldo estudiante\n5. Eliminar estudiante "<< endl; 
		cout << "6. Consultar \n7. Salir " << endl;
		cout << "\n(#)Cual es su opcion ? "; cin >> opcion;
		switch (opcion){
			case 1: registrar_estudiante(estudiantes); break;
			case 2: agregar_producto(productos); break;
			case 3: realizar_compra(estudiantes, productos); break;
			case 4: recargar_saldo(estudiantes); break;
			case 5: eliminarestudiante(estudiantes); break;
			case 6: consultar_estudiante(estudiantes, productos); break;
			case 7: cout <<"Saliendo del programa :)...."<<endl; break;
			default: cout<<"Opcion no valida "<<endl; break;
		}
	}while(opcion != 7);
	system("pause");
	return 0;
}
