#!/bin/sh
set -eu

INFO_FILE="$1"
OUTPUT_FILE="$2"
DETAILS_DIR="${3:-lcov}"

awk -v output_file="$OUTPUT_FILE" -v details_dir="$DETAILS_DIR" '
function html_escape(value, escaped) {
  escaped = value
  gsub(/&/, "\\&amp;", escaped)
  gsub(/</, "\\&lt;", escaped)
  gsub(/>/, "\\&gt;", escaped)
  return escaped
}

function basename(path, parts, size) {
  size = split(path, parts, "/")
  return parts[size]
}

function group_name(file_name, label) {
  label = file_name
  sub(/^s21_decimal_/, "", label)
  sub(/\.c$/, "", label)
  return label
}

function detail_link(file_name, suffix) {
  return details_dir "/src/" file_name suffix
}

BEGIN {
  print "<!DOCTYPE html>" > output_file
  print "<html lang=\"ru\">" >> output_file
  print "<head>" >> output_file
  print "  <meta charset=\"UTF-8\">" >> output_file
  print "  <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">" >> output_file
  print "  <title>s21_decimal coverage</title>" >> output_file
  print "  <style>" >> output_file
  print "    body { font-family: -apple-system, BlinkMacSystemFont, \"Segoe UI\", sans-serif; margin: 32px auto; max-width: 1100px; padding: 0 20px; background: #f6f3ee; color: #1e1b18; }" >> output_file
  print "    h1, h2 { margin: 0 0 12px; }" >> output_file
  print "    p { margin: 0 0 16px; color: #4c4238; }" >> output_file
  print "    .card { background: #fffdf8; border: 1px solid #d9d1c7; border-radius: 16px; padding: 20px 24px; margin-bottom: 20px; box-shadow: 0 12px 30px rgba(30, 27, 24, 0.06); }" >> output_file
  print "    .links { margin: 0 0 14px; }" >> output_file
  print "    .links a { color: #8d3a14; text-decoration: none; margin-right: 14px; font-weight: 600; }" >> output_file
  print "    table { width: 100%; border-collapse: collapse; margin-top: 14px; }" >> output_file
  print "    th, td { text-align: left; padding: 10px 12px; border-bottom: 1px solid #ece2d7; }" >> output_file
  print "    th { font-size: 13px; text-transform: uppercase; letter-spacing: 0.04em; color: #6f6256; }" >> output_file
  print "    .hit { color: #1f6b3b; font-weight: 700; }" >> output_file
  print "    .miss { color: #b33434; font-weight: 700; }" >> output_file
  print "    .muted { color: #776b60; }" >> output_file
  print "    a { color: #8d3a14; }" >> output_file
  print "  </style>" >> output_file
  print "</head>" >> output_file
  print "<body>" >> output_file
  print "  <h1>Coverage по функциям s21_decimal</h1>" >> output_file
  print "  <p>Сводка только по публичным группам. Внутренние хелперы исключены из отчёта. Для подробной раскраски строк используй ссылки на genhtml.</p>" >> output_file
}

/^SF:/ {
  source_file = substr($0, 4)
  if (source_file !~ /\/src\/s21_decimal_[^\/]+\.c$/) {
    current_file = ""
    skip_file = 1
    next
  }
  skip_file = 0
  file_name = basename(source_file)
  current_file = file_name
  file_seen[current_file] = 1
  if (!(current_file in file_order_seen)) {
    file_order[++file_count] = current_file
    file_order_seen[current_file] = 1
  }
  next
}

/^FNA:/ {
  if (skip_file || current_file == "") {
    next
  }
  split($0, parts, ",")
  function_hits[current_file, parts[3]] = parts[2] + 0
  if (!function_seen[current_file, parts[3]]) {
    function_order[current_file, ++function_count[current_file]] = parts[3]
    function_seen[current_file, parts[3]] = 1
  }
  next
}

END {
  for (i = 1; i <= file_count; i++) {
    current_file = file_order[i]
    label = group_name(current_file)
    print "  <section class=\"card\">" >> output_file
    print "    <h2>" html_escape(label) "</h2>" >> output_file
    print "    <div class=\"links\">" >> output_file
    print "      <a href=\"" detail_link(current_file, ".func.html") "\">Функции</a>" >> output_file
    print "      <a href=\"" detail_link(current_file, ".gcov.html") "\">Строки</a>" >> output_file
    print "    </div>" >> output_file
    print "    <table>" >> output_file
    print "      <thead><tr><th>Функция</th><th>Вызовы</th><th>Статус</th></tr></thead>" >> output_file
    print "      <tbody>" >> output_file
    for (j = 1; j <= function_count[current_file]; j++) {
      function_name = function_order[current_file, j]
      hits = function_hits[current_file, function_name]
      status_class = hits > 0 ? "hit" : "miss"
      status_text = hits > 0 ? "Покрыта" : "Не покрыта"
      print "        <tr><td>" html_escape(function_name) "</td><td class=\"muted\">" hits "</td><td class=\"" status_class "\">" status_text "</td></tr>" >> output_file
    }
    print "      </tbody>" >> output_file
    print "    </table>" >> output_file
    print "  </section>" >> output_file
  }

  print "</body>" >> output_file
  print "</html>" >> output_file
}
' "$INFO_FILE"
