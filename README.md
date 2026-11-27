# SMART-AUTO-CLICK-GEODE1

Prototype de mod Geode pour Geometry Dash (Windows).

## État
- Structure CMake et métadonnées Geode présentes.
- Point d'entrée C++ présent.
- Compilation Windows automatisée par GitHub Actions.
- **L'assistance qui corrige les clics n'est pas encore implémentée.** Cette version est uniquement une base compilable à tester.

## Récupérer le build
Après un push, ouvre l'onglet **Actions**, sélectionne **Build Geode Mod**, puis télécharge l'artefact Windows lorsque le workflow a terminé avec succès.

## Compatibilité
Le manifeste actuel cible Geode v5.10.1 et Geometry Dash Windows 2.2081. Il faudra adapter ces versions si ton installation est différente.

## Développement
Le comportement de correction du timing demande une logique de prédiction et des tests en jeu. Aucun clic n'est modifié par cette version.
