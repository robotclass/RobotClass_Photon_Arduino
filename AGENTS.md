# Тестирование RobotClass_Photon

Выполняй команды в PowerShell из корня библиотеки. Для изменений кода запусти
тест протокола и собери все примеры. При проверке на дисплее выполни также
аппаратный тест. В отчёте разделяй результаты каждой проверки и указывай пропуски.

## 1. Протокол без дисплея

Нужен MinGW g++. Заголовки из extras/test имитируют Arduino Stream и Wire.
Используй их только для сборки на ПК.

```powershell
g++ -std=c++11 -I. -Iextras/test *.cpp extras/test/test.cpp -o "$env:TEMP/photon-test.exe"
if ($LASTEXITCODE) { throw "Ошибка сборки теста" }
& "$env:TEMP/photon-test.exe"
if ($LASTEXITCODE) { throw "Ошибка теста протокола" }
```

Ожидается `OK`. Тест проверяет в том числе фрагментацию UART, события перед
ответом, UTF-8, ошибку страницы и обмен с имитацией I²C.

## 2. Сборка примеров для Arduino Uno

Используй Arduino CLI из Arduino IDE и установленное ядро arduino:avr.
Команды только компилируют скетчи. Загрузка на плату не требуется.

```powershell
$cli = "$HOME\AppData\Local\Programs\Arduino IDE\resources\app\lib\backend\resources\arduino-cli.exe"
$config = "$HOME\.arduinoIDE\arduino-cli.yaml"
Get-ChildItem examples -Directory | ForEach-Object {
    Write-Host $_.Name
    & $cli compile --config-file $config --library . --fqbn arduino:avr:uno $_.FullName
    if ($LASTEXITCODE) { throw "Ошибка сборки $($_.Name)" }
}
```

Все скетчи должны собраться. Если песочница Windows мешает запуску avr-g++
с ошибкой Illegal System DLL Relocation, запроси запуск сборки вне песочницы.

## 3. Реальный дисплей Фотон 1.0 на COM12

- Тест рассчитан на уже загруженный интерфейс
  `C:\Devel\Projects\Soft\RobotClass_PhotonIE\examples\cloud-28-touch.bin`.
  Он не проверяет имя BIN. Сверь интерфейс перед записью. Для теста не нужно
  перепрошивать дисплей или загружать новый BIN.
- Открой страницу 0 «Привод». В ней есть шкала, регулятор и нижний ползунок.
  Закрой монитор порта. В extras/test/com.h задан COM12, USB Serial 115200, 8N1.
  При отказе в доступе проверь занятость порта и разрешения песочницы.
- Тест меняет страницы, яркость и значения элементов. Он возвращает страницу 0,
  яркость 255 и значения из BIN. Предыдущие ручные изменения могут быть потеряны.
  Во время автоматической части не касайся экрана.

```powershell
g++ -std=c++11 -DPHOTON_COM_TEST -I. -Iextras/test *.cpp extras/test/cloud.cpp -o "$env:TEMP/photon-cloud.exe"
if ($LASTEXITCODE) { throw "Ошибка сборки теста COM12" }
& "$env:TEMP/photon-cloud.exe"
if ($LASTEXITCODE) { throw "Ошибка проверки COM12" }
```

Ожидаются `Repeated reads 100/100 pairs` и `51 checks, 0 failures`.
Проверяются версия 10 (1.0), шесть страниц, неверные адреса страницы и элемента,
подсветка, запись и восстановление 15 элементов. При сбое проверь, на каком
шаге остановился тест и какие значения нужно восстановить.

## 4. Реальное касание

Сразу перед запуском попроси пользователя в течение ближайших 30 секунд
подвигать нижний ползунок на странице «Привод», не переключая страницу.
Запусти собранный в шаге 3 тест в той же сессии PowerShell.

```powershell
& "$env:TEMP/photon-cloud.exe" touch
if ($LASTEXITCODE) { throw "Проверка касания не пройдена" }
```

Ожидаются строки `Slider event`, затем `PASS restore slider`,
`PASS restore linked gauge` и `PASS slider callback`. Ползунок ID 9 и связанная
шкала ID 5 должны вернуться к 65. Если пользователь не касался экрана,
повтори проверку с его участием или отметь, что касание не проверено.

На COM12 код библиотеки работает на ПК через адаптер Stream. Подтверждение
записи дисплеем не гарантирует правильную отрисовку. Её проверяют визуально.
В этом BIN I²C отключён. Для аппаратной проверки событий I²C потребуется
отдельная конфигурация и буфер Wire не менее 68 байт.
