Algoritmo PROMEDIO
    Definir nombre Como Cadena
    Definir nota Como Real
    Definir resultado Como Cadena
    
    Escribir "Ingrese el nombre del estudiante:"
    Leer nombre
    
    Escribir "Ingrese la nota final del estudiante:"
    Leer nota
    
    Si nota >= 71 Entonces
        resultado = "ha aprobado"
    SiNo
        resultado = "ha reprobado"
    FinSi
    
    Escribir "El estudiante ", nombre, " ", resultado, " la asignatura."
FinAlgoritmo