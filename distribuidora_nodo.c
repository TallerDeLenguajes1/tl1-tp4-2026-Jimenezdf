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
Nodo * buscarTarea (Nodo ** Lista, int idBuscado);


int main(){
    srand(time(NULL));

int idActual = 1000;
char buff[100];
int dur;
int respuesta;
int idBuscado;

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

Nodo * tareaTransferida = buscarTarea(&ListaPendientes,idBuscado);
insertarTarea(&ListaRealizadas, tareaTransferida);
printf("Se registro como finalizada la tarea con ID: %i\n", idBuscado);

printf("\n====Tareas pendientes====\n");
mostrarTareas(ListaPendientes);
printf("====Tareas realizadas====\n");
mostrarTareas(ListaRealizadas);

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
Nodo * buscarTarea(Nodo ** Lista, int idBuscado)
    {
        Nodo * nodoAux = *Lista;
        Nodo * nodoAnt = NULL;
        while(nodoAux != NULL && nodoAux->T.TareaID != idBuscado){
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