#!/bin/sh
set -eu

program=$1
tmp=$(mktemp -d ./.sed-test.XXXXXX)
trap 'rm -rf "$tmp"' EXIT
file="$tmp/input.txt"

check() {
    echo "Проверка — $1"

    printf '%b' "$2" > "$file"
    printf '%b' "$4" > "$tmp/expected"

    "$program" "$file" "$3"

    diff -u "$tmp/expected" "$file"
}

check_error() {
    echo "Проверка — $1"

    printf 'Hello\nAlexander\n' > "$file"
    cp "$file" "$tmp/original"

    code=0

    "$program" "$file" "$2" 2>"$tmp/error" || code=$?

    if [ "$code" -ne 1 ] || [ ! -s "$tmp/error" ]; then
        echo "Ожидались код 1 и сообщение об ошибке" >&2
        exit 1
    fi

    diff -u "$tmp/original" "$file"
}

check 'Замена чисел' 'a12b345\n' 's/[0-9]+/N/' 'aNbN\n'

check 'Удаление строк' 'OK\nDEBUG 7\nEnd' '/^DEBUG/d' 'OK\nEnd'

check 'Нет совпадения' 'abc\n' 's/x/y/' 'abc\n'

check 'Пустая замена' 'abc\n' 's/b//' 'ac\n'

check 'Начало строки' 'abc\n\n' 's/^/> /' '> abc\n> \n'

check 'Конец без переноса' 'abc' 's/$/!/' 'abc!'

check 'Пустой файл' '' 's/^/X/' ''

check 'Пустые совпадения' 'xxa' 's/x*/-/' '-a-'

check 'Удаление пустых строк' 'a\n\nb\n' '/^$/d' 'a\nb\n'

check 'Замена без повторного поиска' 'aa' 's/a/aa/' 'aaaa'

check 'Буквальная замена' 'abc' 's/b/&\1/' 'a&\\1c'

check 'Самое длинное совпадение' 'ab' 's/a|ab/Z/' 'Z'

check_error 'Ошибка в шаблоне' '/[abc/d'

check_error 'Лишний разделитель' '/a/b/d'

check_error 'Пустой шаблон' 's//x/'

echo 'Все проверки пройдены'
