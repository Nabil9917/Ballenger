Kurze Bedienungsanleitung
Steuerung
•	Bewegung der Kugel:
•	W: Vorwärts bewegen
•	A: Links bewegen
•	S: Rückwärts bewegen
•	D: Rechts bewegen
•	Space: Springen

Kamera:
Bewegen Sie die Maus, um die Kamera um die Kugel zu rotieren.
Checkpoints:
Wenn die Kugel ein Checkpoint (Säule) berührt, wird dieser aktiviert und speichert die Position. Bei einem Sturz in die Lava wird die Kugel an diesem Checkpoint neu gestartet.

Beenden:
Drücken Sie ESC, um das Spiel zu beenden.

Ziel des Spiels:
Steuern Sie die Kugel durch die Landschaft, aktivieren Sie alle Checkpoints und vermeiden Sie die Lava, um das Spiel zu gewinnen.

Fremde Quellen:
•	Skybox-Modell: Aus dem Praktikum 5.
•	Heightmap und Balltexture: https://www.dropbox.com/scl/fi/0vsn1xsxdqlujkw1h68lv/Ballenger_Demo.zip?e=2&file_subpath=%2FBallenger+Demo%2FProject&rlkey=mikpskyyw16v7g47pm2parr6a&dl=0
•	Idee des Spiels: https://www.youtube.com/watch?v=aviL3HX3UEc&t=232s


Besonderer Fokus auf bestimmte Funktionen oder elegante Lösungen:

1. Kamerasteuerung
Die Kamera folgt der Kugel und rotiert um sie herum, basierend auf der Mausbewegung. Um ein Durchdringen des Terrains zu verhindern, wird eine Kollisionserkennung zwischen Kamera und Gelände durchgeführt. Die Kamera passt ihre Position dynamisch an, um immer über dem Terrain zu bleiben.
Elegante Lösung:
Die Kamera-Kollision mit dem Terrain wird verhindert, indem die Höhe des Geländes an der aktuellen Kameraposition abgefragt wird (pTerrain->getHeightAt(X, Z)). Falls die Kamera unter das Terrain geraten würde, wird ihre Höhe auf mindestens terrainHeight + 0.5f gesetzt. Zudem sorgt eine sanfte Bewegungsglättung dafür, dass die Anpassung fließend erfolgt und harte Kollisionen vermieden werden.

2. Checkpoint-System
Checkpoints werden durch Säulen dargestellt. Wenn die Kugel ein Checkpoint berührt, ändert sich die Farbe der Säule zu Rot, und die Position wird gespeichert. Bei einem Sturz in die Lava wird die Kugel an diesem Checkpoint neu gestartet.
Elegante Lösung:
Einfache Aktivierungslogik durch Abstandserkennung zwischen Kugel und Checkpoint.
Speichern der Position in einer Variable (respawnPosition), die bei einer Kollision mit Lava verwendet wird.

3. Bewegung der Kugel basierend auf der Kameraausrichtung
Die Kugel bewegt sich immer in die Richtung, in die die Kamera zeigt. Dies wird durch die Berechnung des Kamera-Forward-Vektors und dessen Übergabe an den BallController erreicht.
Elegante Lösung:
Berechnung des Forward-Vektors aus dem Kamera-Yaw-Winkel.
Verwendung dieses Vektors, um die Bewegungsrichtung der Kugel zu bestimmen.

4. Lava-Effekt
Die Lava hat einen dynamischen, animierten Effekt, der durch ein spezielles Shader-Programm erzeugt wird. Die Intensität des Lava-Lichts beeinflusst auch die Beleuchtung des Terrains.
Elegante Lösung:
Verwendung eines benutzerdefinierten Shaders für die Lava, der eine animierte Textur und dynamische Beleuchtung berechnet.




