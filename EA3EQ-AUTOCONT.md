# WSJT-Z con «Auto continuo» (EA3EQ)

Esta rama (`ea3eq-autocont`) es WSJT-Z 2.0.21 de SQ9FVE con **un solo cambio**: la casilla
**«Cont.»** al lado del botón **Auto** (frecuencia de TX libre). Todo lo demás es idéntico al original.

## Qué hace
Con «Cont.» marcada, al final de cada periodo (nunca mientras transmites):

| Situación | Comportamiento |
|---|---|
| Llamando CQ y una estación **que no te llama** se pone en tu frecuencia de TX | Se mueve al hueco libre más cercano (rango Narrow/Wide de *Ajustes → WSJT-Z*) |
| Alguien contesta a tu CQ | No se mueve |
| Cazando un DX, antes de la primera transmisión a él | Busca hueco libre si te pisan |
| Desde la primera transmisión a ese DX | Frecuencia fija hasta que acaba el QSO (DX Call se vacía o cambia) |

Usa la misma función de búsqueda que el botón Auto de WSJT-Z (si tu frecuencia está libre, no se mueve;
si no, el hueco libre más cercano, con ±50 Hz en FT8). La ocupación se mide con los 3 últimos periodos,
sin contar las estaciones que te llaman a ti. El estado de la casilla se guarda con la configuración.

## Ficheros cambiados
- `widgets/mainwindow.ui`: la casilla `cbFreeFreqCont`.
- `widgets/mainwindow.h`: 3 funciones y 3 variables nuevas.
- `widgets/mainwindow.cpp`: guardar y leer la casilla, registrar quién nos llama, recordar a quién
  transmitimos, y la comprobación al final de cada periodo (`contFreeFreqCheck`).

## Compilación para Windows
`.github/workflows/windows-ea3eq.yml` compila en GitHub Actions (MSYS2 / MinGW64, Qt5) y publica un
**ZIP portable**, `WSJT-Z-EA3EQ-win64`: pestaña *Actions* → última ejecución → *Artifacts*.
No se instala: descomprimir y abrir `bin\wsjtx.exe`. Usa la misma configuración que el WSJT-Z instalado.

Licencia: GPLv3, como WSJT-Z y WSJT-X.
