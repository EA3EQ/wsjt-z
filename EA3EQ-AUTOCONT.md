# WSJT-Z con «Auto continuo» (EA3EQ)

Esta rama (`ea3eq-autocont`) es WSJT-Z 2.0.21 de SQ9FVE con **un solo cambio**: la casilla
**«Cont.»** al lado del botón **Auto** (frecuencia de TX libre). Todo lo demás es idéntico al original.

## Qué hace
Con «Cont.» marcada, al final de cada periodo (nunca mientras transmites):

| Situación | Comportamiento |
|---|---|
| Llamando CQ y una estación **que no te llama** se pone en tu frecuencia de TX | Se mueve a un hueco libre: primero en la **zona preferida 1200–1800 Hz**, lo más cerca de 1500 Hz; si está llena, al hueco libre más cercano (rango Narrow/Wide de *Ajustes → WSJT-Z*) |
| Estás libre pero fuera de la zona preferida (y sin QSO en curso) | Entra en la zona si hay hueco; si no, se queda donde está |
| Alguien contesta a tu CQ | No se mueve |
| Cazando un DX, antes de la primera transmisión a él | Busca hueco libre si te pisan |
| Desde la primera transmisión a ese DX | Frecuencia fija hasta que acaba el QSO (DX Call se vacía o cambia) |

Usa la misma función de búsqueda que el botón Auto de WSJT-Z (si tu frecuencia está libre, no se mueve;
si no, el hueco libre más cercano, con ±50 Hz en FT8). La ocupación se mide con los 3 últimos periodos,
sin contar las estaciones que te llaman a ti. El estado de la casilla se guarda con la configuración.

## Zona preferida (1200–1800 Hz, punto ideal 1500 Hz)
Es el centro plano del filtro de datos de 2400 Hz centrado en 1500 Hz. Además, los armónicos de tonos por
encima de unos 1500 Hz caen por encima de 3000 Hz y el filtro de la radio los elimina; los de tonos bajos
(por ejemplo, 800 Hz → 1600 y 2400 Hz) caerían dentro de la banda transmitida. La búsqueda va desde 1500
hacia fuera en pasos de 10 Hz y exige ±50 Hz libres (±80 en FT4, ±160 en FT2). Con «Cont.» marcado, el
botón **Auto** usa la misma preferencia; sin marcar, funciona como en el WSJT-Z original.

## Ficheros cambiados
- `widgets/mainwindow.ui`: la casilla `cbFreeFreqCont`.
- `widgets/mainwindow.h`: 3 funciones y 3 variables nuevas.
- `widgets/mainwindow.cpp`: guardar y leer la casilla, registrar quién nos llama, recordar a quién
  transmitimos, y la comprobación al final de cada periodo (`contFreeFreqCheck`).

## Ajuste necesario para compilar con GCC 16 (no cambia el funcionamiento)
El bloque `COMMON /timer_private/` de `lib/timer_common.inc` (variables `level` y `onlevel` del
cronómetro interno del decodificador) es `threadprivate`. GCC 16 en Windows lo convierte en `.tls_common`,
que el ensamblador no admite. Se ha sustituido por el módulo `lib/timer_private.f90`, con las mismas
variables, también `threadprivate` e inicializadas a 0, y `use timer_private` en `timer_impl.f90`,
`decoder.f90` y `map65_mmdec.f90`. Se ha comprobado con `ft8sim`: una grabación con 4 estaciones se
decodifica igual con 1 y con 4 hilos.

## MAP65 y QMAP (programas de EME) no se incluyen en el ZIP
Con GCC 16, MAP65 no compila (usa `NFFT` sin declarar en `map65/libm65/decode0.f90`). Se han añadido
dos opciones a `CMakeLists.txt`, `WSJT_BUILD_MAP65` y `WSJT_BUILD_QMAP`, activadas por defecto, y la
compilación de Windows de esta rama las desactiva. No afectan a WSJT-Z (FT8, FT4, FT2, JT, WSPR).

## Ham Radio Deluxe y GCC 16: opción -fno-lifetime-dse
`HRDTransceiver.cpp` escribe la cabecera de cada mensaje (tamaño y números «mágicos») dentro de un
`operator new` propio, antes de que empiece la vida del objeto. GCC 16 con `-O3` aplica `-flifetime-dse`
y descarta esas escrituras: HRD recibe cabeceras basura, no contesta y WSJT-Z se queda esperando
(frecuencia a 0 y el proceso no se cierra). La compilación de Windows usa `-fno-lifetime-dse` en C++.
`ea3eq-tests/hrd_lifetime_test.cpp` reproduce el patrón y se ejecuta en cada compilación.

## Compilación para Windows
`.github/workflows/windows-ea3eq.yml` compila en GitHub Actions (MSYS2 / MinGW64, Qt5) y publica un
**ZIP portable**, `WSJT-Z-EA3EQ-win64`: pestaña *Actions* → última ejecución → *Artifacts*.
No se instala: descomprimir y abrir `bin\wsjtx.exe`. Usa la misma configuración que el WSJT-Z instalado.

Licencia: GPLv3, como WSJT-Z y WSJT-X.
