#!/bin/bash
salida=$(./hola)
if [ "$salida" == "Hola Jenkins desde C"]; then
    echo "TEST OK"
    exit 0
else
    echo "TEST FALLIDO: salida inesperada"
    exit 1
fi