# Simple Artificial Intelligence

Archiwalny projekt z listopada 2018 (C++, SFML 2, Visual Studio) napisany od zera bez bibliotek ML i GUI. Symulacja 2D agentów uczących się omijać przeszkody za pomocą własnej sieci neuronowej i neuroewolucji.

Główne elementy:

- Silnik i pętla gry (Engine, Level, GameState) - fizyka, kolizje, obsługa okna i maszyna stanów
- Sieć neuronowa i ewolucja (AIBrain, AIsControl, AIManager, Node, NodeList) - własna struktura sieci, populacja, sortowanie wyników, mutacja wag i kolejne pokolenia
- Konfiguracja i presety (StartMenu, NeuralMenu, ObstacleMenu, ObstacleSettingsManager) - ustawianie parametrów z UI oraz przez pliki: Levelinfo.txt (z domyślnymi fallbackami), scenariusze .pre (Highlands, Jumpy, JumpyHard, JumpyLand) i Last.last
- Podgląd na żywo (AIBrainDisplay, AIsDisplay) - wizualizacja wag i struktury sieci wybranego agenta, przełączanie agentów oraz licznik FPS

Uruchomienie: otworzyć Simple Artificial Intelligence version 2.5.sln w Visual Studio i skompilować (pliki .dll dla SFML 2 są w katalogu projektu).

Sterowanie podglądem agentów: p / o (następny / poprzedni), n / m (przeskok o 10).
