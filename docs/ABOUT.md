# Was ist SGY?

SGY ist eine Switzerland-Global-Enterprise-Version von Watchy. [Watchy](https://watchy.sqfmi.com) ist ein Open-Source-Projekt einer programmierbaren, simplen Uhr, und das Projekt ist ein symbolisches Dankeschön an Euch zu meinem Abschied aus dem VR der SGE. Die vergangenen Jahre im VR haben mir persönlich Spass gemacht, und ich hoffe, dass ich da auch das eine oder andere beitragen konnte. Ich kam zum VR als Digitalexperte, und es hat mich immer wieder inspiriert, die Breite der Schweizer Wirtschaft im globalen Austausch mitzuerleben, über meinen digitalen Tellerrand hinweg.

Mit SGY möchte ich aber zu diesen Wurzeln zurück, die man früher EDV nannte, dann IT, dann Digital und nun AI. Darin steckt das grosse Potenzial von Digitaltechnik, die in diesem Land auch ihre Pioniere hatte und hat. In den fast 50 Jahren, in denen ich mich professionell mit Software befasse, hat sich natürlich viel entwickelt, und es ist kaum abzusehen, wohin sich diese Technik weiterentwickeln will. Ich sage übrigens bewusst *Technik*, weil ihr mich ja vielleicht manchmal als spitzfindig in der Terminologie empfunden habt, für mich aber die präzise Wahl der Worte einen wesentlichen Einfluss auf deren Wirkung hat. Gerade auf der Flughöhe der Arbeit im Verwaltungsrat scheint es mir wichtig, genau zu sein und auf plakative Ausdrücke wie "Technologie" zu verzichten, wenn man Technik meint. Aber ich weiss, dass ich diese Schlacht längst verloren habe, wie schon bald auch die der Rechenzentren, die bald nur noch "Datenzentren" sind.

Ich habe mich als Softwareindustrieller immer dafür eingesetzt, dass Software und Digitaltechnik im Allgemeinen als Exportgut der Schweiz gesehen werden, aber es ist halt so, dass Uhren eines der Markenzeichen des Schweizer Exports sind, und so habe ich mir gedacht, eine Uhr mit Schweizer Software passt gut zu meinem Abschied aus dem VR.

Eine solche Uhr habe ich vor etwa 5 Jahren mal aus Jux bestellt. Es war ein Crowdfunding-Projekt von einem Hardware-Design-Studio aus NYC (Squarofumi), und das vorliegende Modell basiert auf einer leicht modernisierten Hardware.

Die Basis ist ein ESP32-Mikroprozessor beziehungsweise System-on-a-Chip, welcher ähnlich wie Arduinos programmiert werden kann, superwenig Strom verbraucht, Kommunikation (Bluetooth und WLAN) kann und viel schneller ist als der erste Computer, mit dem ich arbeitete: mehrere tausend Mal so schnell wie der Mondlandungscomputer von anno dazumal, bei einigen hundert Mal weniger Stromverbrauch. Das Display ist ein E-Ink-Display (wie ihr es vielleicht von E-Book-Readern kennt). Das ist eine Technik, die sehr wenig Energie verbraucht, um eine Bildschirmdarstellung zu erhalten. Dafür kann diese aber nicht so schnell verändert werden wie bei den LED-Anzeigen von Computerbildschirmen, aber für eine Zeitanzeige, die sich z.B. einmal pro Minute verändert, ist das eine sehr energieeffiziente Technik.

Hardware und Software unterliegen einer Open-Source-Lizenz, welche das Projekt in der Maker-Community populär gemacht hat, sowohl für das Gestalten von neuen Funktionen der Uhr als auch von Gehäuseformen und so weiter.

Für die Darstellung des Zifferblatts habe ich einen kleinen Algorithmus für die textuelle Repräsentation der Zeit in Züridüütsch implementiert (das Codebeispiel weiter unten).

Den Ständer habe ich mit Autodesk Fusion entworfen und dann in Zürich durch Teil3 drucken lassen (wobei auch hier "drucken" eigentlich ein komisches Wort, "schichten" wäre wohl besser; Drucker drucken schon lange nicht mehr ausser vielleicht die Matrix-Drucker beim Boarding am Flughafen).

Wer Lust hat, kann die Software gerne selbst verändern (lassen), es ist alles Open Source und unter [github.com/avckovski/sgy](https://github.com/avckovski/sgy) verfügbar, ebenso ist dort das 3D-Modell des Ständers.

Also eine SGE-Uhr, mit in den USA entworfener Hardware, (vermutlich) in China zusammengebaut, mit Software aus der Schweiz und einem 3D-gedruckten Ständer, ebenfalls entwickelt und gebaut in der Schweiz, und das alles sehr energieeffizient und Open Source. Ihr seht, da steckt viel Botschaft drin! Die Schweiz war immer ein "Maker"-Land, und ich bin stolz darauf, dass ich die Schweizer Wirtschaft ein ganz kleines bisschen mit der SGE mitunterstützen durfte.

## Codebeispiel

Die Minuten werden auf 5 Minuten gerundet; die Abweichung davon (−2 bis +2 Minuten) wird mit "genau", "bald" oder "gsi" ausgedrückt. Aus 15:25 wird so "genau föif vor halbi vieri", aus 15:28 "bald halbi vieri" und aus 15:32 "halbi vieri gsi". Hier der Kern aus `SwissTime.cpp`:

```cpp
namespace {
const char *const HOURS[12] = {"zwölfi", "eis", "zwei", "drü", "vieri", "föifi",
                               "sächsi", "sibni", "achti", "nüni", "zäni", "elfi"};
// index = minutes / 5, for 5..20
const char *const MINUTES[5] = {"", "föif", "zä", "füfzä", "zwänzg"};
} // namespace

int swissTimeWords(int hour24, int minute, const char *out[], int max) {
  int n = 0;
  auto add = [&](const char *w) {
    if (n < max) out[n++] = w;
  };

  int rounded = (minute + 2) / 5 * 5; // 0..60
  int deviation = minute - rounded;  // -2..+2
  int hour = hour24 % 12;
  if (rounded == 60) {
    rounded = 0;
    hour = (hour + 1) % 12;
  }
  const char *cur = HOURS[hour];
  const char *next = HOURS[(hour + 1) % 12];

  if (deviation == 0) add("genau");
  if (deviation == -2) add("bald");

  if (rounded == 0) {
    add(cur);
  } else if (rounded <= 20) {
    add(MINUTES[rounded / 5]);
    add("ab");
    add(cur);
  } else if (rounded == 25) {
    add("föif");
    add("vor");
    add("halbi");
    add(next);
  } else if (rounded == 30) {
    add("halbi");
    add(next);
  } else if (rounded == 35) {
    add("föif");
    add("ab");
    add("halbi");
    add(next);
  } else {
    add(MINUTES[(60 - rounded) / 5]);
    add("vor");
    add(next);
  }

  if (deviation == 2) add("gsi");
  return n;
}
```
