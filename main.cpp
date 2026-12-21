# Sterowanie silnikiem DC za pomocą potencjometrów / joysticka z wyświetlaczem LCD I2C

Projekt oparty na platformie Arduino, który pozwala na sterowanie kierunkiem i prędkością obrotów silnika prądu stałego (DC) za pomocą analogowego elementu sterującego (np. potencjometru lub osi joysticka) oraz wyświetlanie aktualnego stanu na ekranie LCD I2C.

## 🛠️ Wymagane komponenty

* **Arduino** (np. Uno, Nano)
* **Wyświetlacz LCD 16x2** z interfejsem I2C
* **Sterownik silnika / tranzystory** (umożliwiające sterowanie PWM za pomocą `analogWrite`)
* **Silnik DC**
* **Potencjometr** (lub moduł joysticka podłączony do wejścia analogowego)
* Przewody połączeniowe i zasilacze

## 📌 Podłączenie (Pinout)

| Komponent / Piny Arduino | Opis |
| :--- | :--- |
| `Pin 10` (`lewo`) | Sterowanie obrotami w lewo (PWM) |
| `Pin 11` (`prawo`) | Sterowanie obrotami w prawo (PWM) |
| `Pin A0` (`potencjometr`) | Odczyt pozycji z potencjometru / joysticka |
| `SDA / SCL` | Magistrala I2C do wyświetlacza LCD |

## 🚀 Jak to działa?

1. **Odczyt analogowy:** Program sczytuje wartość z pinu `A0` w zakresie od `0` do `1023`.
2. **Strefa STOP (Martwa strefa):** Wartości odczytu w przedziale `507 – 517` traktowane są jako pozycja neutralna (`0`). Silnik jest zatrzymany, aby uniknąć drgań i losowego ruchu przy zwolnieniu manipulatora.
3. **Kierunek i prędkość:**
   * **Obrót w lewo (`< 507`):** Pozycja jest skalowana w zakresie `0` do `100` (dodatnia), a prędkość silnika wzrasta proporcjonalnie od `0` do `255` za pomocą sygnału PWM.
   * **Obrót w prawo (`> 517`):** Pozycja jest skalowana w zakresie `0` do `-100` (ujemna), a silnik kręci się w przeciwnym kierunku.
4. **Optymalizacja LCD:** Ekran odświeża się tylko wtedy, gdy wartość pozycji ulegnie zmianie, co eliminuje efekt migotania tekstu.

## 📦 Wymagane biblioteki

Przed kompilacją kodu upewnij się, że masz zainstalowaną bibliotekę:
* **LiquidCrystal_I2C** (można ją pobrać przez Menedżer Bibliotek w Arduino IDE).

## 📄 Kod programu

```cpp
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

const int lewo = 10;
const int prawo = 11;
const int potencjometr = A0;

LiquidCrystal_I2C lcd(0x27, 16, 2);

int poprzedniaPozycja = 999;

void setup() {
  pinMode(lewo, OUTPUT);
  pinMode(prawo, OUTPUT);

  lcd.init();
  lcd.backlight();
}

void loop() {
  int odczyt = analogRead(potencjometr);
  int pozycja;

  // Strefa STOP
  if (odczyt >= 507 && odczyt <= 517) {
    pozycja = 0;
  }
  // Obrót w lewo - wartości dodatnie
  else if (odczyt < 507) {
    pozycja = map(odczyt, 507, 0, 0, 100);
  }
  // Obrót w prawo - wartości ujemne
  else {
    pozycja = map(odczyt, 517, 1023, 0, -100);
  }

  // Aktualizacja LCD tylko przy zmianie liczby
  if (pozycja != poprzedniaPozycja) {
    lcd.setCursor(0, 0);
    lcd.print("     "); // Kasowanie poprzedniej liczby
    lcd.setCursor(0, 0);
    lcd.print(pozycja);
    poprzedniaPozycja = pozycja;
  }

  // Sterowanie silnikiem
  if (odczyt >= 507 && odczyt <= 517) {
    analogWrite(lewo, 0);
    analogWrite(prawo, 0);
  }
  else if (odczyt < 507) {
    int predkosc = map(507 - odczyt, 0, 507, 0, 255);
    analogWrite(prawo, 0);
    analogWrite(lewo, predkosc);
  }
  else {
    int predkosc = map(odczyt - 517, 0, 506, 0, 255);
    analogWrite(lewo, 0);
    analogWrite(prawo, predkosc);
  }

  delay(50);
}
