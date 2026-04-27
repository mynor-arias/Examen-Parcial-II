# Parcial II - Estructuras de Datos

Nombre: Mynor Arias
Carne: 9941-24-18934

## Descripcion

Programa en C++ que pide numeros enteros al usuario y los guarda en distintas estructuras segun la regla:

- pares positivos van a la cola
- impares positivos van a la pila
- negativos van a la lista simple
- el cero no se guarda

Tambien se lleva un historial en una lista doblemente enlazada y se puede armar un arbol bst con los positivos cuando el usuario lo pida en el menu.

## Estructuras usadas

- punteros
- memoria dinamica (new y delete)
- struct
- nodos
- lista simple
- pila
- cola
- lista doble
- arbol bst

## Como funciona

Cuando se ingresa un numero el programa lo clasifica segun su valor y lo manda a la estructura que le toca. Tambien lo agrega al historial guardando el orden y a que estructura fue.

El arbol bst no se construye al ingresar los numeros, solo se arma cuando se elige la opcion 6 del menu, ahi se recorre la pila y la cola y se van metiendo los valores al arbol.

La opcion 7 elimina de la lista de negativos los que tienen magnitud menor a 10 (osea -8, -5, etc se borran pero -10, -25 se quedan).

La opcion 10 vacia la pila a una lista, vacia la cola a otra lista, las muestra y vuelve a armar el bst.



## Menu


1. ingresar numeros
2. mostrar pila
3. mostrar cola
4. mostrar lista negativos
5. mostrar historial
6. construir bst
7. eliminar negativos magnitud menor a 10
8. buscar en bst
9. estadisticas
10. reorganizar
0. salir


## Prueba

Si se ingresan estos 8 numeros: 15, 22, -8, 7, 0, 30, -25, 11

- pila: 11 7 15
- cola: 22 30
- lista negativos: -8 -25
- ceros rechazados: 1
- al construir el bst sale: inorden 7 11 15 22 30