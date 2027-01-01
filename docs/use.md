# M-Film for the Nikon D610: use

*Date: 1 January 2027 · Author: handmixed*

## Loading a film

1. Set the camera to NEF, with the card in slot 1.
2. Turn the camera off and on. Do not take photos before opening M-Film: it only uses memory nothing has touched since the camera was turned on.
3. Setup menu > Save/load settings > **Save settings**.
4. The first time, it asks for six buttons: up, down, left, right, OK and MENU. Press and release each one.
5. Choose a film and press **OK**. If one was already loaded, it asks you to confirm with another OK. Wait for "Ready for 36 photos".
6. **Turn the camera off and on before shooting.**

## Moving around the shelf

- **On the films:** left and right change the film, and up goes to the menu. Holding down marks a favourite.
- **On the top menu** (Recent, Colour, Slide, B&W and Cine): left and right change the shelf. Down or OK go back to the films.
- **MENU** leaves. The INFO button is shown on screen, but does nothing on the D610.

## Shooting

The next 36 photos already have their XMP prepared, with the same number each NEF will get. The camera does not tell you when you reach photo 36.

From photo 37 there is no XMP. Go back to *Save settings*: M-Film says how many photos are missing one and, with OK, creates them for the loaded film. Then you can choose another.

## Opening the photos

Copy each NEF **together with its XMP** to the same folder and open it in Camera Raw. The film's colour appears as an M-Film profile with adjustable strength, and you can change or remove any setting. It has been checked with Camera Raw 17.3.1. Lightroom Classic uses the same kind of file, but has not been tried.

## Limits

- XMP files left over from an unfinished roll stay on the card. Choosing another film replaces the ones for the next 36 photos. If you do not want the rest, delete them on a computer.
- If the camera changes folder or restarts its numbering, those photos have no XMP until you go back to *Save settings*.
- An XMP that already has content, for a photo already taken, is never touched.
- Grain and colour are an approximation. Exposure is not calibrated for the D610, and some films may come out dark.
- M-Film does not develop photos inside the camera: the NEF is developed on the computer.
- To be asked for the buttons again, delete `MFSET.DAT` from the card.
