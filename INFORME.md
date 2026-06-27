# p2-GPUShaderToy : Pràctica 2: 2025-26

En aquest fitxer cal que feu l'informe de la pràctica 2. Aneu omplint la informació que us demanem.

## Equip:

**Equip:** Adrià Suárez Batllori (HadriX5), Alejandro Garbiras Orozco (AlejandroGarbirasOrozco)

## Informe de progrés

Cal que aneu indicant a cada fitxa les tasques que heu realitzat i les que no, donant resposta a les preguntes que es formulen en l'enunciat.

### Features (marqueu les que heu fet i qui les ha fet)

Fitxa 2:

- [x] PAS 1: Afegint una transformació geomètrica de translació
    - [x] PAS 1.1. Estudia el codi que fa rotacions
    - [x] PAS 1.2. Càlcul de translacions globals de l'escena
    - [x] PAS 1.3. Mou només el darrer objecte que s'ha carregat
    - Estudiants que hi han participat: AlejandroGarbirasOrozco

- [x] PAS 2: Material Shader (modificació de Material i pas a la GPU)
    - [x] PAS 2.1. Exploració d'on es declaren els materials
    - [x] PAS 2.2. Creació de shaders i modificació de GPUMaterial
    - [x] PAS 2.3. Inicialització, activació i desactivació dels shaders
    - [x] PAS 2.4. Assignació de shader a cada objecte
    - Estudiants que hi han participat: HadriX5

- [x] PAS 3: Normal Shader (pas de variables in/out)
    - [x] PAS 3.1. Creació del shader de normals
    - Estudiants que hi han participat: AlejandroGarbirasOrozco

- [x] PAS 4: Pas de les llums a la GPU
    - [x] PAS 4.1. Pas de la llum ambient global a la GPU
    - [x] PAS 4.2. Pas d'una llum puntual a la GPU
    - [x] PAS 4.3. Pas d'un conjunt de llums a la GPU
    - Estudiants que hi han participat: HadriX5

- [x] PAS 5: Phong Shader
    - [x] PAS 5.1. Creació de diferents tipus de shaders
    - Estudiants que hi han participat: AlejandroGarbirasOrozco

- Fitxa 3:
    - [x] PAS 1. Textures
    - Estudiants que hi han participat: AlejandroGarbirasOrozco

- Opcionals:
    - [x] Gouraud shading HadriX5
    - [x] Cel o Toon Shading (tècnica no realista) HadriX5
    - [x] Èmfasi de siluetes HadriX5
    - [x] Indirect texture mapping
    - [ ] Environmental mapping
    - [ ] Reflexions amb el background
    - [ ] Transparències amb el background

### Explicació de la pràctica

- **Organització de la pràctica**
    - Descriu com us heu organitzat : Cada participant ha fet un pas, comunicant-nos amb dubtes i resolucions quan ha sigut necessari.
- **Decisions a destacar**
    - Comenteu les decisions que heu pres: Encara que els tests no passen, les fotografies result and exepcted son exactament iguals, i el professor ens ha assegurat que es pendrien com a correctes.

## Preguntes Fitxa 2

### Pas 1

- **Es mouen ambdues esferes de forma igual?** Sí, abans de modi-
  ficar el codi es mouen de forma idèntica perquè s'aplica una matriu de
  transformació global a tota l'escena.

- **El moviment de ratolí, quan es fa una translació, comença des
  de la darrera rotació dels objectes?** Sí, es busca que es respecti
  l'orientació dels eixos locals.

- **Com caldria modificar el codi per poder tenir transformacions
  diferents per cadascun dels objectes carregats?** Cal treure la matriu
  de transformació global de l'escena i convertir-la en un atribut exclusiu de
  cada instància de GPUObject.

- **Decideix des de quina classe i quan cal passar la matriu de Trans-
  formaci ́o Geomètrica a la GPU: en el toGPU(), en el draw(), en
  el paintGL()?** S'ha de passar al mètode draw() de la classe objecte,
  just abans de dibuixar-lo, per actualitzar el shader amb la seva matriu
  concreta.

- **Cal fer alguna inicialització de la matriu quan es crea un objecte
  nou?** Sí, cal inicialitzar-la forçosament amb la Matriu Identitat.

- **Si ara la mous amb el ratolí, només es mou ella? O es mouen
  les dues esferes?** Un cop ben implementat, sí, només s'hauria de moure
  la darrera carregada. No s'han de moure totes dues ja que s'ha separat
  correctament l'atribut de la matriu.

### Pas 2

- **Des d'on caldrà que cridis a toGPU de la classe Material?** Cal
  cridar-ho dins del mètode draw() de cada objecte, immediatament després
  d'activar el programa del seu shader, perquè cada geometria utilitzi els
  seus propis valors visuals.

- **Des d'on es cridarà aquest mètode? Des del toGPU() d'objecte?
  Des del draw() d'objecte?** S'ha de fer des del draw() perquè, igual que
  amb les matrius geomètriques, cada objecte ha de carregar el seu propi
  material al shader just abans de ser pintat a la pantalla.

- **A quin lloc del codi hauries d'activar el shader de cada objecte?**
  Al mètode draw() de cada objecte, hauriem d'executar un program->use()
  concret per al material associat.
- **Quina informació caldrà passar al nou shader?** S'han de passar les
  tres matrius clàssiques (Model, Vista, Projecció) i els atributs del Material
  de l'objecte actual.
- **Des de quins punts del programa penses que es millor passar-
  les?** La Matriu Model i el Material s'haurien de passar al draw() de cada
  objecte. Per estalviar recursos, les matrius Vista i Projecció s'haurien de
  passar fora dels bucles, directament des de updateCamera() o a l'inici del
  paintGL(), ja que afecten per igual a tota l'escena.

### Pas 4

- **Caldria actualitzar-la a la GPU des d'algun altre lloc?** Sí, hauríeu
  d'actualitzar-la tant a l'inici del programa (a initScene()) per establir el
  valor, com també sempre que s'activi un shader nou, ja que aquest element
  global necessita reassignar la referència cada vegada al seu uniform.

- **Quan cal cridar aquest mètode? Dins de initializeGL()?** Sí, obli-
  gatòriament, per pre-configurar tota l'escena als shaders la primera ve-
  gada. **Cada vegada que es visualitza l'escena?** No es necessari al
  paintGL() en cada fotograma si el shader no canvia i l'usuari no n'ha mo-
  gut l'estat. **Cada vegada que canvia el shader?** Sí, ja que el nou
  shader no manté la memòria uniform de l'anterior i se li ha de transmetre
  de nou tota la il·luminació. **Cada vegada que canvia la llum?** Sí, quan
  l'usuari fa algun retoc a la interfície i crida al callback.

- **Quan hauries cridar a updateAllLights()?** En situacions de recàrrega
  de context complet o quan la GUI necessita aplicar estats globals que
  forcen actualitzar tot el paquet de llums simultàniament.

- **Podria haver alguna ocasi ́o on només calgui passar una de les
  llums i no totes?** Sí, hi ha mètodes com l'updateSingleLight() destinats
  per a quan l'usuari només mou un regulador de la GUI exclusiu d'una sola
  llum, i així s'estalvia processador.

### Pas 5

- **Com calcularàs Blinn-Phong?** Utilitzant coordenades de món o
  coordenades de càmera? Calculant el vector Halfway amb la direcció
  a la Càmera per simular reflexos sobre la normal de geometria local.

- **Com serà aquesta variable al shader? Uniform? O IN?** Ser`a
  Uniform, ja que es tracta de dades generals per a tot model, en relació a
  la posició general.

- **A quin shader hauràs de calcular la f ́ormula de Blinn-Phong?** En
  el cas del Gouraud Shader, sempre s'efectua el càlcul matemàtic a l'etapa
  inicial de vèrtexs (Vertex Shader).

- **On s'implementarà el càlcul del color per a tenir més trencament
  entre las games de colors? Necessites uns nous vertex-shader i
  fragment-shader?** Es farà directament dins del Fragment Shader. Sí,
  necessitarem nous vèrtex i fragment shader, com el fragment exigeix salts
  matemàtics com tabulacions condicionalitzades de llum, s'ha de crear el
  seu corresponent Shader de fitxer associat.

### Screenshots

#### Translació i rotació d'objectes

![Translació i rotació d'objectes](imgs/Translacio_rotacio.png)

#### Escena amb 3 cubs

![Escena amb 3 cubs](imgs/3_cubs.png)

#### Monkey amb shader Gouraud

![Monkey amb shader Gouraud](imgs/Monkey_gouraud.png)

#### Monkey amb visualització de normals

![Monkey amb visualització de normals](<imgs/Monkey_Normal (1).png>)

#### Monkey amb textura i Phong

![Monkey amb textura i Phong](imgs/Monkey_Texture_Phong.png)

#### Mesh amb il·luminació Phong

![Mesh amb il·luminació Phong](imgs/Mesh_phong.png)

#### Escena opcional 2

![Escena opcional 2](imgs/Opcional_2.png)

#### Escena del robot

![Escena del robot](imgs/Robot.jpeg)

## Banc de proves

En el codi de la pràctica trobareu un petit banc de proves per comprovar els resultats obtinguts.

### Estructura de les dades de prova

El banc de proves està organitzat dins de la carpeta `test/` i fa servir una estructura simple per comparar renders generats amb renders de referència.

- `test/scenes/`: escenes d'entrada (fitxers `.json`) que es passen al binari amb l'opció `--scene`.
- `test/reference/`: imatges de referència (fitxers `.png`) amb el resultat esperat per a cada escena.

### Execució d'una escena (via binari)

El binari `P2-GPUShaderToy` admet paràmetres per executar una escena puntual i, opcionalment, comparar el resultat.

Paràmetres disponibles:

- `--help` o `-h`: mostra l'ajuda.
- `--scene <fitxer>`: carrega una escena en iniciar.
- `--out <fitxer>`: guarda el render generat.
- `--with-gui`: exporta el render amb la GUI composada.
- `--reference <fitxer>`: activa mode comparació contra una imatge de referència.
- `--diff-out <fitxer>`: guarda la imatge de diferències.
- `--json-out <fitxer>`: guarda un JSON amb el resultat de comparació.
- `--tolerance <0..255>`: tolerància màxima per canal (RGB) en la comparació.

Exemple:

```bash
./build/P2-GPUShaderToy \
  --scene test/scenes/1cub.json \
  --reference test/reference/1cub.png \
  --out test/result/1cub_result.png \
  --diff-out test/result/1cub_diff.png \
  --json-out test/result/1cub_result.json \
  --tolerance 0
```

Notes:

- `--tolerance`, `--diff-out` i `--json-out` requereixen `--reference`.
- En mode comparació no es pot usar `--with-gui`.

### Autoinforme

Per generar l'autoinforme de proves (HTML) fem servir el script `test/test_rendering.py`.

Aquest procés utilitza la carpeta `test/result/` com a carpeta de sortida (fitxers generats i informe final).

1. Crear i activar el virtual environment de Python:

```bash
cd test
python3 -m venv .venv
source .venv/bin/activate
pip install -r requirements.txt
```

2. Executar totes les proves:

```bash
python3 test_rendering.py \
  --scenes-folder scenes \
  --expected-folder reference \
  --out-folder result \
  --bin ../build/P2-GPUShaderToy
```

Opcionalment, podeu afegir tolerància global:

```bash
python3 test_rendering.py \
  --scenes-folder scenes \
  --expected-folder reference \
  --out-folder result \
  --bin ../build/P2-GPUShaderToy \
  --tolerance 2
```

3. Visualitzar resultats:

- Obriu `test/result/report.html` al navegador per veure el resum visual.
- Reviseu els fitxers `*_result.json` per veure mètriques detallades per escena.
- Per cada escena també es generen `*_result.png`, `*_expected.png` i `*_diff.png`.
