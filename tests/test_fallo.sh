#!/bin/bash
# Pruebas de programa_fallo. Ejecuta TODAS y al final devuelve 1 si alguna falla.
# Uso: bash tests/test_fallo.sh [ruta_al_binario]

BIN="${1:-./programa_fallo}"
FALLOS=0
TOTAL=0

# prueba "nombre" "salida esperada" argumentos...
prueba() {
    local nombre="$1" esperado="$2"; shift 2
    TOTAL=$((TOTAL + 1))
    local obtenido
    obtenido=$(timeout 10 "$BIN" "$@" 2>&1)
    if [ "$obtenido" == "$esperado" ]; then
        echo "  [OK]    $nombre"
    else
        echo "  [FALLO] $nombre"
        echo "          esperado: $esperado"
        echo "          obtenido: $obtenido"
        FALLOS=$((FALLOS + 1))
    fi
}

echo "== Suma =="
prueba "Suma de 1 2 3"                  "Suma: 6"            suma 1 2 3

echo "== Media =="
prueba "Media de 1 2 3 (exacta)"        "Media: 2.00"        media 1 2 3
prueba "Media de 1 2 4 (con decimales)" "Media: 2.33"        media 1 2 4

echo "== Maximo =="
prueba "Maximo de 3 9 2"                "Maximo: 9"          maximo 3 9 2
prueba "Maximo de negativos"            "Maximo: -2"         maximo -5 -2 -9

echo "== Factorial =="
prueba "Factorial de 5"                 "Factorial: 120"     factorial 5
prueba "Factorial de 13"                "Factorial: 6227020800" factorial 13

echo
echo "Resultado: $((TOTAL - FALLOS)) de $TOTAL pruebas correctas, $FALLOS fallidas"
[ $FALLOS -eq 0 ] && exit 0 || exit 1
