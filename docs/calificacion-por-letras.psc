Algoritmo CalificacionPorLetras
    Definir nombre Como Cadena
    Definir nota Como Real
    Definir letra Como Cadena
    Definir estado Como Cadena
    
    Escribir "Ingrese el nombre del estudiante:"
    Leer nombre
    
    Escribir "Ingrese la nota final del estudiante:"
    Leer nota
    
    Si nota >= 90 Entonces
        letra = "A"
        estado = "APROBADO"
    SiNo
        Si nota >= 80 Entonces
            letra = "B"
            estado = "APROBADO"
        SiNo
            Si nota >= 71 Entonces
                letra = "C"
                estado = "APROBADO"
            SiNo
                Si nota >= 60 Entonces
                    letra = "D"
                    estado = "REPROBADO"
                SiNo
                    letra = "F"
                    estado = "REPROBADO"
                FinSi
            FinSi
        FinSi
    FinSi
    Escribir "Estudiante: ", nombre
    Escribir "Nota obtenida: ", nota
    Escribir "Calificacion: ", letra
    Escribir "Estado: ", estado
FinAlgoritmo