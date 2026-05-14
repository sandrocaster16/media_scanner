# Media Scanner

## Требования

- С++17
- CMake 3.14

## Сборка

```bash
mkdir build
cmake --build build
```

## Запуск

```bash
./media_scanner [-d <directory>] [-i <interval_seconds>]
```

- `-d`, `--dir`: Путь к каталогу для сканирования
- `-i`, `--interval`: Интервал сканирования в секундах

Результаты сканирования доступны по адресу:<br>
[http://localhost:1234/media_files](http://localhost:1234/media_files)