Descripción General
Este proyecto simula el clásico Problema de los Filósofos Comensales (Dining Philosophers Problem), un ejercicio fundamental en ciencias de la computación diseñado para explorar los desafíos de la programación concurrente.
El objetivo es gestionar un conjunto de recursos compartidos (tenedores) entre múltiples procesos (filósofos) utilizando hilos (threads) y mutexes. El desafío principal es implementar un sistema que prevenga interbloqueos (deadlocks) y la inanición (starvation), asegurando que todos los filósofos puedan comer y que ninguno espere indefinidamente.

🧠 Conceptos Aprendidos
Durante el desarrollo de este proyecto, he profundizado en los siguientes temas:
Multithreading: Creación y gestión de hilos de ejecución concurrentes.
Sincronización: Uso de pthread_mutex_t para proteger secciones críticas y evitar condiciones de carrera.
Gestión de Recursos: Implementación de estrategias para la asignación segura de recursos compartidos (los tenedores).
Prevención de Deadlocks: Aplicación de reglas (como el orden asimétrico de recogida de tenedores) para evitar que el sistema se bloquee permanentemente.
Manejo del Tiempo: Uso de gettimeofday() para una medición precisa del tiempo y simulación de eventos.

🛠️ Uso y Compilación
Requisitos

El proyecto está escrito en lenguaje C y se compila utilizando make. 
Es compatible con compiladores estándar como gcc o clang.

Compilación:

Clona el repositorio y usa el comando make:
bash
git clone url del repo
cd philo
make
Ejecución:

El programa acepta los siguientes argumentos de línea de comandos:
bash
./philo [número_de_filósofos] [tiempo_a_morir] [tiempo_a_comer] [tiempo_a_dormir] [número_de_veces_a_comer_opcional]
