#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>   

typedef struct Tarea{ 
int TareaID;//Numérico autoincremental comenzando en 1000 
char *Descripcion;  //       
int Duracion; // entre 10 – 100  
} Tarea;  

typedef struct Nodo{ 
Tarea T;  
struct Nodo *Siguiente;  
} Nodo; 

void limpiarBuffer(){
    int c;
    while((c=getchar()) != '\n' && c!= EOF) {}
}

Tarea CargarTarea(int id,char * descrip, int dur);
Nodo * crearListaVacia();
Nodo * crearNodo(Tarea T);
void insertarTarea(Nodo ** Lista, Nodo * Nodo);
void mostrarTareas(Nodo * ListaPendientes);
Nodo * transferirTarea (Nodo ** Lista, int idElegido);
void buscarPorId(Nodo * Lista, int idBuscado);
void buscarPorPalabra(Nodo * Lista, char * palabra);


int main(){
    srand(time(NULL));

int idActual = 1000;
char buff[100];
int dur;
int respuesta;
int idElegido;
int idBuscado;
char palabra[50];
int opcion;

Nodo * ListaPendientes = crearListaVacia();
Nodo * ListaRealizadas = crearListaVacia();

do
{  
    printf("Ingrese descripcion de la tarea: \n");
    fgets(buff,sizeof(buff),stdin);
    
    printf("ingrese la duracion de la tarea: \n");
    scanf("%i", &dur);
    limpiarBuffer();

    Tarea TareaCargada = CargarTarea(idActual,buff,dur);
    Nodo * NuevoNodo = crearNodo(TareaCargada);
    
    insertarTarea(&ListaPendientes, NuevoNodo);
    printf("Se cargo la tarea pendiente: %i\n", idActual);
    idActual++;

    
    printf("Quiere cargar otra tarea?\n 1 = si, 2 = no\n");
    scanf("%i",&respuesta);
    limpiarBuffer();
}while(respuesta == 1);

printf("\n--Elija una tarea para marcarla como realizada--\n");
mostrarTareas(ListaPendientes);

printf("Ingrese el ID de la tarea elegida:\n");
scanf("%i", &idBuscado);
limpiarBuffer();

Nodo * tareaTransferida = transferirTarea(&ListaPendientes,idElegido);
insertarTarea(&ListaRealizadas, tareaTransferida);
printf("Se registro como finalizada la tarea con ID: %i\n", idElegido);

printf("\n====Tareas pendientes====\n");
mostrarTareas(ListaPendientes);
printf("====Tareas realizadas====\n");
mostrarTareas(ListaRealizadas);

printf("\n---Buscar tarea por ID o Palabra---\n");
printf("Ingrese 1 para buscar por id\n");
printf("Ingrese 2 para buscar por palabra\n";
scanf("%i", &opcion);
limpiarBuffer();

if(opcion == 1){
    printf("ingrese el id a buscar: \n");
    scanf("%i", &idBuscado);
    limpiarBuffer();
}

  return 0;  
}

Tarea CargarTarea(int id,char * descrip, int dur)
    {
        Tarea nuevaTarea;
        nuevaTarea.TareaID = id;
        nuevaTarea.Duracion = dur;
        nuevaTarea.Descripcion = (char  *) malloc((strlen(descrip) + 1) * sizeof(char));
        strcpy(nuevaTarea.Descripcion,descrip);
        return nuevaTarea;
    }
Nodo * crearNodo(Tarea T)
    {       
        Nodo * TPendiente = (Nodo *) malloc(sizeof(Nodo));
        TPendiente->T=T;
        TPendiente->Siguiente = NULL;
        
        return TPendiente;
    }
Nodo * crearListaVacia()
    {
        return NULL;
    }

void insertarTarea(Nodo ** Lista, Nodo * Nodo)
    {   
        Nodo->Siguiente= *Lista;
        * Lista  = Nodo;
    }
void mostrarTareas(Nodo * ListaPendientes){
    int cont=1;
    Nodo * aux = ListaPendientes;
    while(aux != NULL){
        printf("%i)\nID: %i || Duracion: %i || Descripcion: %s\n", cont, aux->T.TareaID, aux->T.Duracion, aux->T.Descripcion);
        aux = aux->Siguiente;
        cont++;
    }
}
Nodo * transferirTarea(Nodo ** Lista, int idElegido)
    {
        Nodo * nodoAux = *Lista;
        Nodo * nodoAnt = NULL;
        while(nodoAux != NULL && nodoAux->T.TareaID != idElegido){
            nodoAnt = nodoAux;
            nodoAux = nodoAux->Siguiente;
        }

        if(nodoAux != NULL)
        {
            if(nodoAux == *Lista){
                *Lista =  nodoAux->Siguiente;
            }
            else 
            {
                nodoAnt->Siguiente = nodoAux->Siguiente;
            }

        nodoAux->Siguiente = NULL;
        }
        return nodoAux;
    }
void buscarPorPalabra(Nodo * Lista, char * palabra)
{
    Nodo * aux =  Lista;
    while(aux && strstr(aux->T.Descripcion, palabra) != NULL){
        aux = aux->Siguiente;
    }
    return aux;

}
void buscarPorId(Nodo * Lista, int idBuscado){
    Nodo * aux = Lista;
    while(aux && aux != idBuscado){
        aux = aux->Siguiente;
    }
    return aux;
}