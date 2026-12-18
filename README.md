# Escola Evangelista

Terror psicológico + ação/terror · Unreal Engine 5.6 · C++ nos sistemas, Blueprints para ajuste.

## Divisão de trabalho
- **Código C++ (Source/):** sistemas — interação, puzzles, personagens, combate, IA. Escrito com auxílio do Claude.
- **Blueprints e Content/:** design, level design, arte, áudio e ajuste de valores — game designer.
- Placeholders de terceiros: sempre registrar em [CREDITS.md](CREDITS.md).

---

## 1. Preparar a máquina (uma vez)
1. **Unreal Engine 5.6** pelo Epic Games Launcher.
2. **Visual Studio 2022** (Community serve) com as cargas de trabalho:
   - *Desenvolvimento de jogos com C++* (marque "Unreal Engine installer" e o SDK do Windows 10/11)
   - *Desenvolvimento para desktop com C++*
3. Git + Git LFS (já instalados).

## 2. Abrir o projeto
1. Clique com o botão direito em `EscolaEvangelista.uproject` → **Generate Visual Studio project files**.
2. Dê dois cliques no `.uproject`. A Unreal vai perguntar se quer compilar os módulos → **Sim**.
   - Se der erro, abra `EscolaEvangelista.sln`, selecione **Development Editor / Win64** e compile (Ctrl+Shift+B). Copie o erro para o Claude.
3. Sempre que o código C++ mudar: feche o editor e compile de novo (ou use Live Coding: Ctrl+Alt+F11 para mudanças só em `.cpp`).

## 3. Estrutura de pastas sugerida em Content/
```
Content/
  EE/
    Input/          IA_* e IMC_*
    Part1/
      Blueprints/   BP_Nick, BP_Door_*, BP_Keypad_*, BP_Note_*
      UI/           WBP_* da Parte 1
    Part2/
    Maps/           L_Escola, L_Teste_Interacao
    Materials/      (shader PSX virá aqui)
  Placeholders/     um subpasta por fonte (Kenney/, Quaternius/...)
```

---

## 4. Configurar a Nick (Parte 1)

### 4.1 Input (Content/EE/Input)
Crie (botão direito → Input):

| Asset | Value Type |
|---|---|
| `IA_Move` | Axis2D (Vector2D) |
| `IA_Look` | Axis2D (Vector2D) |
| `IA_Interact` | Digital (bool) |
| `IA_Run` | Digital (bool) |
| `IA_Flashlight` | Digital (bool) |
| `IA_Inventory` | Digital (bool) |

Crie `IMC_Nick` (Input Mapping Context) com o mapeamento proposto (você decide os finais — no GDD está "A definir"):

| Ação | Tecla | Modificadores |
|---|---|---|
| IA_Move | W | Swizzle Input Axis Values (YXZ) |
| IA_Move | S | Swizzle Input Axis Values (YXZ) + Negate |
| IA_Move | D | — |
| IA_Move | A | Negate |
| IA_Look | Mouse XY 2D-Axis | Negate (desmarque X, deixe só **Y**) |
| IA_Interact | E | — |
| IA_Run | Left Shift | — |
| IA_Flashlight | F | — |
| IA_Inventory | Tab | — |

### 4.2 BP_Nick
1. Content Browser → botão direito → Blueprint Class → busque **EENickCharacter** → nome `BP_Nick`.
2. Em *Class Defaults → Input*, preencha `IMC_Nick` e todos os `IA_*`.
3. Ajuste à vontade: `Walk Speed`, `Run Speed`, `Can Run`, `Has Flashlight`, `Flashlight Starts On`, e o componente `Flashlight` (intensidade, cone, cor).

### 4.3 GameMode
1. Blueprint Class → **Game Mode Base** → `BP_GM_Part1`. Em *Default Pawn Class* coloque `BP_Nick`.
2. No mapa: *World Settings → GameMode Override* = `BP_GM_Part1`.

---

## 5. Objetos interagíveis

### Classes disponíveis
| Classe C++ | Para que serve | Eventos para usar no Blueprint |
|---|---|---|
| `EEInteractableActor` | base de qualquer objeto (bilhete, interruptor, gaveta) | **On Interacted** |
| `EEDoor` | porta com tranca e animação | **On Tried Locked**, OnDoorOpened/Closed/Unlocked |
| `EEKeypadLock` | cadeado numérico (Puzzle 1) | **Open Keypad UI**, **On Code Correct**, **On Code Wrong** |

Qualquer Blueprint também pode implementar a interface **EEInteractable** (Class Settings → Interfaces) sem herdar dessas classes.

### Porta (BP_Door)
1. Blueprint filho de `EEDoor`. Troque a malha do componente `Mesh`.
2. Mova o `Mesh` (não o `Hinge`) para que a **borda da dobradiça fique em cima do Hinge** e a porta se estenda para o lado da **seta verde (Y)**. Se você montou para o lado contrário, use `Open Angle` negativo.
3. Para a porta do almoxarifado: marque `Locked`.
4. Em **On Tried Locked**, toque um som de maçaneta ou mostre uma fala da Nick.

### Cadeado (Puzzle 1 — Almoxarifado)
1. Blueprint filho de `EEKeypadLock` (`BP_Keypad`). Coloque no mapa, defina `Code` e, nos detalhes da instância, `Linked Door` = a porta do almoxarifado.
2. Crie o widget `WBP_Keypad` com botões 0–9, apagar e confirmar, e uma variável `Keypad` (tipo `BP_Keypad`, *Expose on Spawn*).
3. No `BP_Keypad`, evento **Open Keypad UI**:
   `Create Widget (WBP_Keypad, Keypad = self)` → `Add to Viewport` → `Enter UI Mode (Get Player Controller, widget)`
4. No widget, botão confirmar: `Keypad → Submit Code (texto digitado)`. Se retornar true → `Remove from Parent` → `Exit UI Mode`.
5. Botão/tecla de sair (Esc via *On Key Down* no widget): `Remove from Parent` → `Exit UI Mode`.

### Prompt de interação na tela
1. Widget `WBP_HUD_Part1` com um Text no centro.
2. No `BP_Nick`, evento **Begin Play**: crie o widget, adicione ao viewport e faça *Bind Event to On Focus Changed* no componente `Interaction`. No evento: se `New Focus` é válido → mostra o texto `Prompt`; senão → esconde.
3. Debug: no componente `Interaction`, marque `Draw Debug` para ver o raio de interação.

---

## Próximos sistemas planejados
- [ ] Documentos/bilhetes com DataTable + inventário simples
- [ ] Item-chave (Puzzle 2) e acesso ao computador (Puzzle 3)
- [ ] Evento do e-mail e transição de partes
- [ ] Shader/post-process PSX
- [ ] Parte 2: agentes, troca, armas, zumbis, checkpoints, VICTOR
