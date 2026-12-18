@echo off
rem Strong Pickle - compilation locale Windows (sans GitHub)
rem Prerequis : Visual Studio 2022 (charge "Developpement Desktop en C++") + CMake 3.22 ou plus.
rem JUCE 8.0.15 est telecharge en archive zip au premier lancement (pas de git), ou pris dans un dossier JUCE\ a cote de CMakeLists.txt.
rem Pour utiliser une autre copie locale de JUCE : COMPILER_Windows.bat "C:\chemin\vers\JUCE"
cd /d "%~dp0"
set "HERE=%CD%"
if not "%HERE:~200,1%"=="" echo ATTENTION : chemin du projet tres long, risque de depasser la limite de 260 caracteres de Windows.
rem restes d'une configuration ratee (telechargement de JUCE interrompu)
if exist "build\_deps\juce-subbuild" if not exist "build\_deps\juce-src\CMakeLists.txt" rmdir /s /q "build\_deps\juce-subbuild"
set JUCEOPT=
if not "%~1"=="" set JUCEOPT=-DJUCE_DIR="%~1"
cmake -B build -G "Visual Studio 17 2022" -A x64 %JUCEOPT% || goto :err
cmake --build build --config Release --parallel || goto :err
echo.
echo Done : build\StrongPickle_artefacts\Release\VST3\Strong Pickle.vst3
echo Copiez ce dossier dans C:\Program Files\Common Files\VST3 (ou votre dossier VST3).
pause
exit /b 0
:err
echo ECHEC de la compilation.
pause
exit /b 1
