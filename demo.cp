# demo.cp - Contoh pemakaian modul fmt
#
# Jalankan dari folder ini:
#   mkdir -p modules && cp fmt.cp modules/
#   cplus demo.cp
#
# Atau pasang dari registry: cplus install fmt
#
# Catatan: fungsi C+ butuh semua argumen terisi, jadi pakai nil
# untuk memakai nilai default (mis. karakter padding atau separator).

import "fmt"

print("== Padding ==")
print("[" + fmt.pad_left("42", 6, "0") + "]")
print("[" + fmt.pad_right("Nama", 8, ".") + "]")
print("[" + fmt.pad_center("hi", 6, "*") + "]")
print("[" + fmt.pad_right("kiri", 10, nil) + "]")

print("")
print("== Angka ==")
print(fmt.number(1234567, 0, 0, nil))      # 1,234,567
print(fmt.number(1234.5, 0, 2, nil))       # 1,234.50
print(fmt.number(1234.5, 0, 2, "."))       # 1.234,50
print(fmt.number(-9876543, 0, 0, nil))     # -9,876,543
print("[" + fmt.number(42, 8, 0, nil) + "]")   # lebar minimal 8

print("")
print("== Tabel tanpa border ==")
let orang = []
push(orang, {"nama": "Ayu", "umur": 16, "kota": "Bandung"})
push(orang, {"nama": "Budi", "umur": 0, "kota": "Jakarta"})
print(fmt.table(orang, ["nama", "umur", "kota"], nil))

print("")
print("== Tabel dengan border ==")
print(fmt.table(orang, ["nama", "umur", "kota"], {"border": true}))

print("")
print("== Tabel rata kanan dengan label ==")
let belanja = []
push(belanja, {"item": "Kopi", "qty": 3, "harga": 15000})
push(belanja, {"item": "Teh", "qty": 10, "harga": 8000})
let kolom = [{"key": "item", "label": "Item"}, {"key": "qty", "label": "Qty"}, {"key": "harga", "label": "Harga"}]
print(fmt.table(belanja, kolom, {"border": true, "align": "right"}))

print("")
print("== Progress bar ==")
for i in range(0, 11, 5) {
    print(fmt.progress(i, 10, 10, "Unduh"))
}
print(fmt.progress(3, 8, 10, "Batch"))

