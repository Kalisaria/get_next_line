*Este proyecto ha sido creado como parte del currículo de 42 por dmeyer.*

# Get Next Line

## Descripción

`get_next_line` es una función en C que devuelve, en cada llamada, la siguiente
línea de un descriptor de archivo:

```c
char	*get_next_line(int fd);
```

El objetivo del proyecto es aprender a manejar **memoria dinámica**,
**variables estáticas** y **lecturas parciales** con `read`, sin perder datos
entre llamadas.

Comportamiento:

- Devuelve la línea leída, **incluyendo su `\n`**. La última línea no lleva `\n`
  si el archivo no termina con uno.
- Devuelve `NULL` cuando no queda nada por leer o si ocurre un error.
- Funciona con archivos, tuberías y `stdin`.
- Solo usa `read`, `malloc` y `free`. No usa libft, `lseek` ni variables globales.
- Se compila con `-D BUFFER_SIZE=n`. Si no se indica, el valor por defecto es 42.

**Parte bonus**: la misma función con **una sola variable estática** que
gestiona **varios descriptores de archivo a la vez** (por ejemplo, alternar
llamadas sobre los `fd` 3, 4 y 5 sin mezclar sus datos).

### Archivos

| Parte | Archivos |
|---|---|
| Obligatoria | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| Bonus | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` |

## Instrucciones

Compilación de la parte obligatoria (con un `main.c` propio):

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
./gnl archivo.txt
```

Compilación de la parte bonus:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 main.c get_next_line_bonus.c get_next_line_utils_bonus.c -o gnl_bonus
```

`BUFFER_SIZE` puede tomar cualquier valor positivo (1, 42, 9999, 10000000...).
Para detectar errores y fugas de memoria:

```bash
cc -Wall -Wextra -Werror -g -fsanitize=address -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o gnl
```

Ejemplo de uso:

```c
int		fd = open("archivo.txt", O_RDONLY);
char	*line = get_next_line(fd);

while (line)
{
	printf("%s", line);
	free(line);
	line = get_next_line(fd);
}
close(fd);
```

El código cumple la Norma de 42 (versión 4.1).

## Algoritmo y justificación

### Estructura de datos

El estado de lectura se guarda en una **lista enlazada simple** (`t_list`) dentro
de una **variable estática**. Cada nodo contiene **una línea ya separada**, con
su `\n` si lo tiene. Así, el sobrante de un `read` que trae varias líneas se
conserva entre llamadas sin volver a analizarlo.

- Parte obligatoria: `static t_list *lst;`
- Bonus: `static t_list *lst[FD_MAX];`, un array indexado por `fd`, que sigue
  siendo **una sola variable estática** (`FD_MAX` vale 4096). Cada llamada
  trabaja solo con `lst[fd]`, por lo que los datos de un descriptor nunca se
  mezclan con los de otro.

### Funciones (10 en total)

La Norma limita cada `.c` a 5 funciones, y esto fija el reparto:

| Fichero | Función | Cometido |
|---|---|---|
| `get_next_line.c` | `get_next_line` | Función principal |
| | `ft_read_to_list` | Hace un `read` y añade lo leído a la lista |
| | `ft_split` | Trocea una cadena en nodos, uno por línea |
| | `ft_worddup` | Copia `len` caracteres a un string nuevo |
| | `length_senten` | Longitud hasta un carácter (con `'\0'` hace de `strlen`) |
| `get_next_line_utils.c` | `ft_add_node` | Crea un nodo y lo añade al final |
| | `ft_lstpop` | Quita la cabeza de la lista y devuelve su contenido |
| | `ft_lstclear` | Libera toda la lista |
| | `ft_strjoin` | Une dos cadenas (acepta `s1 == NULL`) |
| | `ft_lst_needs_read` | Indica si hay que seguir leyendo |

### Flujo de `get_next_line(fd)`

1. Si `fd < 0` o `BUFFER_SIZE <= 0` (y, en el bonus, `fd >= FD_MAX`), devuelve `NULL`.
2. Mientras `ft_lst_needs_read` diga que falta una línea completa, llama a
   `ft_read_to_list`. Hace falta leer cuando la lista está vacía, o cuando solo
   tiene un nodo y este no acaba en `\n`.
3. `ft_read_to_list` reserva el buffer con `malloc`, hace **un** `read` y pone el
   `'\0'` final. Después extrae con `ft_lstpop` el fragmento pendiente de la
   línea anterior (si lo hay), lo **une** con lo recién leído mediante
   `ft_strjoin` y **trocea** el resultado con `ft_split`.
4. Si `read` devuelve 0 (fin de archivo), el fragmento pendiente vuelve a
   la lista tal cual: es la última línea, sin `\n`.
5. Si `read` o `malloc` fallan (-1), se vacía la lista con `ft_lstclear` y se
   devuelve `NULL`.
6. Finalmente, se extrae la cabeza con `ft_lstpop` y se devuelve.

### Por qué este diseño

- **Lee lo mínimo**: solo se llama a `read` cuando la lista no puede aportar una
  línea completa. Nunca se carga el archivo entero.
- **`BUFFER_SIZE` pequeño (1)**: una línea puede necesitar muchas lecturas. Por
  eso se usa un `while` en vez de un `if`.
- **`BUFFER_SIZE` grande (9999, 10000000)**: un `read` puede traer muchas líneas,
  y el sobrante queda en la lista estática. El buffer se reserva con `malloc`
  porque un array en la pila de ese tamaño la desbordaría.
- **Unir antes de trocear**: así una línea que cruza dos lecturas no necesita un
  caso especial, y el fin de archivo se resuelve solo.
- **Doble puntero (`t_list **`)**: las funciones que modifican la lista reciben la
  dirección del puntero de cabeza. De este modo, quitar o añadir el primer nodo
  actualiza la variable estática real y no una copia.
- **Sin fugas**: todos los caminos de error liberan lo reservado. Se ha comprobado
  con AddressSanitizer, incluso simulando fallos de `malloc`.

### Límites conocidos

- Con líneas **muy largas** (cientos de miles de caracteres) y un `BUFFER_SIZE`
  muy pequeño, el coste crece de forma cuadrática, porque cada lectura vuelve a
  unir y trocear el fragmento acumulado.
- Con archivos binarios el comportamiento es indeterminado, como permite el
  enunciado: un byte nulo se interpreta como fin de cadena.
- Bonus: los descriptores ≥ `FD_MAX` devuelven `NULL`. Si se deja un `fd` a medias
  y el sistema reutiliza ese número para otro archivo, se leerían primero los
  restos del anterior.

## Recursos

- `man 2 read`, `man 3 malloc`, `man 3 free`.
- *The Norm*, versión 4.1 (documentación de 42) y el repositorio de la
  norminette: https://github.com/42School/norminette
- Kernighan, B. y Ritchie, D., *The C Programming Language*: punteros, memoria
  dinámica y variables `static`.
- Beej's Guide to C Programming: punteros y listas enlazadas.
- Documentación de AddressSanitizer (GCC/Clang): detección de errores de memoria
  y fugas.

### Uso de IA

Se ha utilizado **Claude (Anthropic)** como apoyo en estas tareas:
- **Pruebas**: scripts para comprobar distintos `BUFFER_SIZE`, varios descriptores
  alternados, tuberías, fallos simulados de `malloc` y fugas con AddressSanitizer.
- **Documentación**: Como apoyo para la creación de este README.

Se ha utilizado **Deepseak** como apoyo en estas tareas:
 -**Desmoralizador**: siempre intento que dejara de usar listas.
