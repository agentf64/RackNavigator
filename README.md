# Fighting Pint for VCV Rack

**Navigator · ABC Sequencer · ABC Voice 8 · ABC Voice 16**

Fighting Pint brings a rack-navigation utility and a text-based music sequencer with optional voice expanders to VCV Rack. All four modules are distributed together under the **FightingPint** plugin slug.

|Module|Purpose|
|-|-|
|**Navigator**|Open a pop-out minimap and jump around large patches.|
|**ABC Sequencer**|Play tunes written in ABC notation, with polyphonic pitch/gate, clocking, quantization and tune management.|
|**ABC Voice 8**|Eight independent ABC voice rows with pitch, gate or attack/decay output.|
|**ABC Voice 16**|Sixteen independent ABC voice rows in two banks.|

## Contents

* [About the project](#about-the-project)
* [Navigator](#navigator)
* [ABC Sequencer](#abc-sequencer)

  * [Quick start](#abc-quick-start)
  * [ABC notation reference](#abc-notation-reference)
  * [Tune management](#tune-management)
  * [Transport and clocking](#transport-and-clocking)
  * [Connections and quantizer](#connections-and-quantizer)
  * [Polyphonic quantizer](#polyphonic-quantizer)
  * [Right-click options](#right-click-options)
  * [Voice expanders](#voice-expanders)
  * [Chords and harmony annotations](#chords-and-harmony-annotations)
  * [Themes and saved settings](#themes-and-saved-settings)
* [Troubleshooting](#troubleshooting)
* [Compatibility and licensing](#compatibility-and-licensing)

## About the project

I have used VCV Rack since version 1 and wanted a quick way to navigate increasingly large patches. Navigator takes inspiration from the overview/minimap found in image-editing applications.

I am also primarily a folk musician and often work with ABC notation in traditional music practice. I wanted to use those same plain-text tunes directly in my music-making tools, rather than always entering them in a piano roll or notation editor.

These modules were developed with assistance from AI. I designed and tested the functionality around my own musical workflows and am sharing the source so others can use, study and improve it.

ABC notation was developed by Chris Walshaw and is especially common for folk and traditional music. Learn more at [abcnotation.com](https://abcnotation.com/).

\---

## Navigator

Navigator is a compact utility module that opens a **pop-out minimap** of the current rack. I use it to jump between a mixer section off screen and my voices.

### Opening the minimap

The default shortcut is:

* **Windows / Linux:** `Alt + M`
* **macOS:** `Option + M`

Press the shortcut once to open the map. Press it again to close it.

You can customize the shortcut in Navigator's right-click menu. Quick-set options include:

* Plain **M** key
* **Middle mouse button**
* **Reset hotkey to Alt+M**

The middle-mouse option distinguishes a click from a drag, allowing normal rack panning to continue.

### Using the minimap

1. Add a **Navigator** module to your patch.
2. Press your configured hotkey to open the minimap.
3. **Left-click** a location on the map to center the rack view there. The minimap closes after navigation.
4. To dismiss without navigating, press the hotkey again, press **Esc**, or click outside the minimap.

The minimap shows module positions and the current visible rack area. Navigator's global shortcut handling is active only while a Navigator module is present in the patch.

### Appearance and preferences

Choose **Dark panel** or **Light panel** in the right-click menu. Both plugins store their shortcut and theme preferences in their user settings.

\---

## ABC Sequencer

ABC Sequencer reads ABC music notation and plays it in VCV Rack. It offers **four tune slots**, polyphonic V/Oct and gate outputs, a key-aware quantizer, flexible clocking and two optional voice expanders for multipart arrangements.

My workflow is to copy and past from the abc text files on my computer or in an online editor.

### ABC quick start

1. Add **ABC Sequencer** to your patch.
2. Paste an ABC tune. For a minimal example:

```abc
   X:1
   T:Simple Scale
   M:4/4
   L:1/4
   Q:120
   K:C
   C D E F | G A B c |
   ```

4. Connect the sequencer's **V/OCT** and **Gate** outputs to a compatible polyphonic instrument or voice chain.
5. Press **PLAY**. If an external clock is connected, playback waits for the next incoming clock pulse.
6. For separate `V:` parts, place **ABC Voice 8** or **ABC Voice 16** immediately to the right of the sequencer.

The sample above is an illustrative ABC example, not a transcription of the screenshot in the original manual.

### ABC notation reference

The sequencer implements a practical subset of ABC notation:

|ABC element|Meaning|
|-|-|
|`T:`|Tune title displayed in the tune list.|
|`M:`|Meter, such as `4/4` or `3/4`.|
|`L:`|Default note length, such as `1/4` or `1/8`.|
|`Q:`|Tune tempo, used when no external clock is connected.|
|`K:`|Key or mode; supplies key display and diatonic quantization.|
|`V:`|Voice declaration; declaration order maps to expander rows.|
|`z` or `x`|Rest.|
|`\[CEG]`|Simultaneous polyphonic note chord.|
|`"C"` or `"Am7"`|Quoted harmony annotation; optionally played on the last expander row.|
|`|: ... :|

Durations are multiples of `L:`. For example, with `L:1/4`, `C4` lasts four quarter-note units. Quoted chord symbols do not consume beats, and unsupported quoted words remain annotations.

ABC is a broad notation standard; this module does not claim to implement every feature of it.

### Tune management

* **Four LCD rows** show tune titles from `T:`. Click a row to select or cue a tune; double-click a nonempty row to start it.
* The **up/down controls** reorder the selected tune while playback is stopped.
* The **delete control** clears a tune.
* **EDIT** opens the scrollable text editor. Tune text is stored with the Rack patch.
* The **Tunes** context submenu includes editing, exporting an `.abc` file, paste, copy and clear operations.
* Drag an `.abc` file onto a tune row to import it.
* Use `Ctrl+V` or `Ctrl+C` while hovering over a tune row to paste or copy its ABC text.

### Transport and clocking

|Control or option|Behavior|
|-|-|
|**PLAY**|Start playback; with an external clock, wait for the next pulse.|
|**STOP**|Stop and return to the tune at which the current playback run began.|
|**RESET**|Reset the beat/repeat state and stop playback where available through the transport implementation.|
|**PREV / NEXT**|Navigate between nonempty tunes.|
|**Repeats**|Enable repetition and select 2, 3, 4 or infinite repeats.|
|**Continue to next tune**|Automatically advance at the end of a tune.|
|**End of tune list**|Choose whether to loop or stop.|
|**EOC trigger mode**|Select Plugin Repeat, ABC Repeat or Next Tune.|

**Tempo precedence:**

1. External **CLOCK IN**, when connected.
2. A valid `Q:` field in the current tune.
3. The user-entered fallback BPM.

**External clock resolution** is selectable at **1, 4 or 24 PPQN**. The internal **CLOCK OUT** generates **4 PPQN** while playing. When an external clock is connected, CLOCK OUT passes its incoming voltage through, including while playback is stopped.

### Connections and quantizer

|Connection|Function|
|-|-|
|**CLOCK IN / CLK OUT**|External clock input and internal clock/external passthrough output.|
|**PLAY / STOP IN**|Transport trigger inputs.|
|**PREV / NEXT IN**|Tune navigation trigger inputs.|
|**V/OCT / Gate OUT**|Polyphonic pitch and 10 V gate for the primary part.|
|**EOC OUT**|10 V end-of-cycle pulse according to the selected mode.|
|**Q IN / Q OUT**|Independent polyphonic diatonic quantizer.|
|**KEY OUT**|Key tonic as V/Oct, with an octave offset from **-4 to +4**.|

The quantizer uses the recognized `K:` field from the currently playing tune. **If no recognized `K:` field is available, Q OUT is an exact passthrough of Q IN.** The key display shows `---` when the key is unavailable.

### Polyphonic quantizer

The **Q IN / Q OUT** section is an independent, **fully polyphonic** quantizer. It is not restricted to the notes generated by ABC Sequencer: you can feed it pitch CV from other modules while the sequencer is playing a tune.

**Using multiple sources:**

1. Connect pitch CV from several sources, such as separate sequencers, random pitch generators or keyboard controllers, to the channels of a **polyphonic cable**. If the sources have individual monophonic outputs, combine them first with a suitable polyphonic merge module.
2. Connect that polyphonic cable to **Q IN**.
3. Connect **Q OUT** to a polyphonic destination, or split the channels again for separate voices.
4. Play a tune containing a recognized `K:` field. Each incoming pitch channel is quantized independently to the scale implied by that key.

For example, four different pitch sources combined into four polyphonic channels can be quantized at the same time, with each channel retaining its own pitch movement. The quantizer does **not** combine the sources into a chord or generate additional channels; it processes the channels already present at Q IN.

**Important:** If the currently playing tune has no recognized `K:` field, **every channel passes through unchanged**. The quantizer is separate from the sequencer's V/OCT and Gate playback outputs; it does not require those outputs to be connected.

### Right-click options

Right-click the relevant module to access settings that do not have dedicated panel controls. The following options are described in this manual:

|Module|Context-menu settings or actions|
|-|-|
|**Navigator**|Configure the minimap hotkey (including **M**, **middle mouse button**, and reset to the default), and choose light or dark appearance.|
|**ABC Sequencer**|Tune operations (edit, copy, paste, export and clear); external clock PPQN (**1 / 4 / 24**); fallback tempo; repeat/next-tune and EOC behavior; and key-output octave offset (**-4 to +4**).|
|**ABC Voice 8 / ABC Voice 16**|Enable or disable **A/D** envelopes; enable optional **quoted chord-symbol playback**; select light or dark appearance.|

### Voice expanders

Connect **one** expander directly to the **right** of ABC Sequencer. A **green LINK indicator** confirms a valid connection.

|Expander|Voices|Width|Layout|
|-|-|-|-|
|**ABC Voice 8**|1–8|16 HP|One bank of eight voice rows.|
|**ABC Voice 16**|1–16|32 HP|Two banks of eight voice rows.|

Each row has polyphonic **V/OCT**, **Gate/A-D**, **Attack** and **Decay** controls.

When **A/D** is enabled, a rising gate starts an attack followed by a decay, producing a 0–10 V envelope:

* **Attack:** 0.001–2 seconds
* **Decay:** 0.005–5 seconds

Disable A/D in the expander's right-click menu to send the original gate instead.

### Chords and harmony annotations

Two chord features are distinct:

1. **Quoted chord symbols**, such as `"C"` or `"Am7"`, can be enabled for playback in the expander's right-click menu. The last row, voice 8 or voice 16, is used for this optional output **only when that normal voice is unoccupied**. Normal ABC notes take priority. Repeated identical chord annotations can retrigger the A/D envelope.
2. **Bracketed note chords**, such as `\[CEG]`, emit their notes simultaneously on polyphonic channels. Use a polyphonic downstream instrument to hear them together.

### Themes and saved settings

* The expanders have charcoal **dark** and pale-gray **light** themes, with a contrasting final row.
* Expander A/D, chord and theme settings are saved in the patch.
* ABC Sequencer saves tune text, selected slot, clock resolution, fallback tempo, key octave and playback options in the patch.

\---

## Troubleshooting

|Symptom|Check|
|-|-|
|**Navigator hotkey does nothing**|Add a Navigator module to the patch; check the configured shortcut and avoid typing into a text field.|
|**Navigator opens while panning**|Use a click rather than a middle-mouse drag, or choose a keyboard hotkey.|
|**No ABC playback**|Verify the tune is not empty, check cables and see whether an external clock is connected but not ticking.|
|**Expander LINK is off**|Place the expander immediately to the right of ABC Sequencer.|
|**Quoted chord output is silent**|Enable chord playback and ensure the final normal voice is unoccupied.|
|**Quantizer appears inactive**|Check for a recognized `K:` field; without one, the quantizer intentionally passes through unchanged.|
|**Incorrect playback speed**|Check external PPQN first, then `Q:`, then fallback BPM.|
|**Missing artwork**|Check the exact capitalization and filenames of files in `res/`.|

## Compatibility and licensing

* **Host:** VCV Rack 2 plugin built using the Rack SDK and C++ source.
* **Testing:** The combined Windows build has been compiled, installed and functionally tested by the developer. macOS and Linux builds have not yet been verified for the combined release.
* **License:** **GPL-3.0-or-later**. Consult the repository's `LICENSE.txt` for the authoritative distributed license terms.
* **AI disclosure:** The author used AI assistance in development and is sharing the source for inspection, reuse and improvement under the project's license.



**Author:** Fighting Pint · [Fighting Pint website](https://www.fightingpint.com)  
**Original Navigator source and documentation:** [RackNavigator](https://github.com/agentf64/RackNavigator)  
**ABC notation reference:** [abcnotation.com](https://abcnotation.com/)

