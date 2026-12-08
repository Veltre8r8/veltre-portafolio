Algoritmo Factura
    Definir leche, harina, mani, azucar Como Entero
    Definir subtotal, impuesto, total Como Real
    
    Escribir "ingrese cantidad de leche la chiricana"
    Leer leche
    
    Escribir "ingrese cantidad de harina la perfecta"
    Leer harina
    
    Escribir "ingrese cantidad de mani turron"
    Leer mani
    
    Escribir "ingrese cantidad de azucar morena"
    Leer azucar
    
    subtotal = (leche * 1.45) + (harina * 1.10) + (mani * 0.75) + (azucar * 1.30)
    impuesto = subtotal * 0.07
    total = subtotal + impuesto
    
    Escribir "Subtotal: ", subtotal
    Escribir "ITBMS 7%: ", impuesto
    Escribir "Total a pagar: ", total
FinAlgoritmo