
/* ============================================================================
 *  case_data.c - THE STORY. Case File 05: The Last Piece.
 *  To change the case, edit only this file (and CULPRIT_INDEX in game.h).
 *
 *  Suspect order : 0 Eleanor, 1 Richard, 2 Victoria, 3 Thomas,
 *                  4 Dr. Adrian Cross
 *  Clue order    : 0 Burned Letter, 1 Pocket Watch, 2 Wax Cylinder,
 *                  3 Brass Key, 4 Notebook Page, 5 Fabric Fiber
 * ========================================================================= */

#include <stdio.h>
#include <string.h>
#include "game.h"

static void setClue(Evidence *e, const char *name, const char *obs,
                    const char *analysis, int pointsTo)
{
    snprintf(e->name, sizeof e->name, "%s", name);
    snprintf(e->description, sizeof e->description, "%s", obs);
    snprintf(e->analysis, sizeof e->analysis, "%s", analysis);
    e->pointsTo = pointsTo;
    e->collected = 0;
    e->analyzed = 0;
}

static void setSuspect(Suspect *s, const char *name, const char *role,
                       const char *alibi,
                       const char *q1, const char *a1,
                       const char *q2, const char *a2,
                       const char *q3, const char *a3)
{
    const char *q[QUESTIONS_PER] = { q1, q2, q3 };
    const char *a[QUESTIONS_PER] = { a1, a2, a3 };

    snprintf(s->name, sizeof s->name, "%s", name);
    snprintf(s->role, sizeof s->role, "%s", role);
    snprintf(s->alibi, sizeof s->alibi, "%s", alibi);

    for (int i = 0; i < QUESTIONS_PER; i++) {
        snprintf(s->questions[i], sizeof s->questions[i], "%s", q[i]);
        snprintf(s->answers[i], sizeof s->answers[i], "%s", a[i]);
        s->asked[i] = 0;
    }

    s->questioned = 0;
}

void loadCaseData(GameState *g)
{
    /* ---------------- EVIDENCE (observation + hidden lab result) ---------------- */

    setClue(&g->clues[0], "The Burned Letter",
        "A partially burned letter lies among the ashes in the fireplace. "
        "Most of its contents have been destroyed, but one sentence remains "
        "legible: \"You will regret changing the will.\" The paper is charred "
        "along its edges, and part of the signature is missing.",
        "LAB RESULT: The handwriting matches Eleanor's. The surviving portions "
        "refer to a disagreement over the divorce settlement and inheritance. "
        "The letter establishes a personal dispute.", 0);

    setClue(&g->clues[1], "The Broken Pocket Watch",
        "A damaged pocket watch lies beside the victim's desk. Its glass is "
        "cracked, its casing is scratched, and its hands have stopped at "
        "9:27 PM. The initials R.B. are engraved on its back.",
        "LAB RESULT: The watch belongs to Richard. Examination reveals that "
        "its internal spring was damaged by impact. Its stopped hands cannot "
        "establish the time of Alexander's death. The damage is consistent "
        "with the earlier argument Richard described.", 1);


    setClue(&g->clues[2], "The Cracked Wax Cylinder",
        "An old brown wax cylinder is discovered inside a wooden case beneath "
        "a stack of documents. Its outer surface is cracked, and portions of "
        "its label have worn away. The remaining handwriting includes the "
        "name Alexander Whitmore and a date. The cylinder appears to contain "
        "an old voice recording.",
        "LAB RESULT: The cylinder was too fragile for ordinary playback. "
        "Optical examination recovered portions of the original recording. "
        "Alexander can be heard discussing falsified ownership documents "
        "and warning someone that the truth would be exposed before midnight. "
        "A damaged section prevents the identity of the other speaker from "
        "being established. The recording confirms that Alexander knew about "
        "the forged documents, but it does not identify the murderer.", 2);

    setClue(&g->clues[3], "The Brass Key",
        "A brass key lies on the floor near the study's secondary entrance. "
        "Its surface carries faint smudges, and its teeth show signs of wear. "
        "There is no visible label or name to identify its owner.",
        "LAB RESULT: The key matches the secondary entrance lock and came "
        "from the estate's security key cabinet. Records indicate it was "
        "removed at 8:10 PM. The key was wiped, preventing useful fingerprint "
        "identification. Its presence near the entrance does not establish "
        "who removed or used it.", 3);

    setClue(&g->clues[4], "The Torn Notebook Page",
        "A torn sheet of paper is found beneath a stack of documents. It "
        "contains handwritten notes, crossed-out entries, and references "
        "to historical records. One sentence remains readable: "
        "\"He knows everything.\" The rest of the page is incomplete.",
        "LAB RESULT: The handwriting matches Dr. Adrian Cross. The notes "
        "refer to missing historical records and discrepancies in the "
        "ownership of a collection connected to Alexander. The page suggests "
        "that its writer was concerned about something Alexander had discovered, "
        "but it does not establish involvement in the death.", 4);

    setClue(&g->clues[5], "The Dark Fabric Fiber",
        "A small dark fiber is caught on the edge of the victim's desk. "
        "It appears to have separated from a piece of clothing. Its material "
        "and origin cannot be determined through ordinary visual inspection.",
        "LAB RESULT: The fiber is consistent with the fabric of Dr. Cross's "
        "archival work coat. Traces of restoration wax on the fiber are also "
        "consistent with the material used in his workshop. Neither finding "
        "is conclusive alone, but both place material associated with his "
        "work in the study.", 4);


  /* ---------------- SUSPECTS ---------------- */

// ============================================================
// SUSPECT 0: ELEANOR WHITMORE
// ============================================================

setSuspect(&g->suspects[0],
    "Eleanor Whitmore",
    "Alexander's estranged wife",
    "Eleanor claims she spent most of the evening in the drawing room. "
    "Their marriage had deteriorated, but she denies entering the study.",

    "When did you last speak with Alexander?",
    "Earlier that evening. He mentioned changes to the estate, "
    "but we disagreed about them.",

    "What was your relationship like recently?",
    "It was hardly a marriage anymore. He made decisions without me. "
    "I intended to challenge his will, not harm him.",

    "Can anyone confirm where you were?",
    "I was alone for part of the evening. A housemaid passed by, "
    "but I cannot recall exactly when."
);


// ============================================================
// SUSPECT 1: RICHARD BLACKWOOD
// ============================================================

setSuspect(&g->suspects[1],
    "Richard Blackwood",
    "Alexander's business partner",
    "Richard admits arguing with Alexander. He claims he left the study "
    "and remained on the garden terrace until the commotion.",

    "What happened during your last meeting with Alexander?",
    "We argued over the company's ownership records. "
    "He accused me of withholding information.",

    "Why were you arguing about the records?",
    "He wanted to investigate old transactions. "
    "I warned him that reopening the matter could damage the company.",

    "Where were you after the argument?",
    "On the garden terrace. I checked my pocket watch before leaving. "
    "It was working then. I never returned to the study."
);


// ============================================================
// SUSPECT 2: VICTORIA HALE
// ============================================================

setSuspect(&g->suspects[2],
    "Victoria Hale",
    "Alexander's financial secretary",
    "Victoria claims she spent most of the evening in the accounts office. "
    "She admits briefly leaving but denies entering the study.",

    "What was your responsibility in Alexander's estate?",
    "I handled his financial correspondence and private records. "
    "Some documents were accessible only to me and Alexander.",

    "Did you know about the wax cylinder?",
    "Yes. I helped organize his recordings. One concerned ownership "
    "records that contradicted the official accounts.",

    "Did you leave the accounts office that evening?",
    "Briefly. I retrieved a document from the records room, "
    "then returned. I never entered the private study."
);


// ============================================================
// SUSPECT 3: THOMAS REED
// ============================================================

setSuspect(&g->suspects[3],
    "Thomas Reed",
    "Head of estate security",
    "Thomas claims he monitored the security system at the gatehouse. "
    "However, records show that a key was removed earlier that evening.",

    "What were your duties that evening?",
    "I monitored the entrances and security records. "
    "Everything seemed normal until the alarm sounded.",

    "Why was a key removed from the security cabinet?",
    "The secondary entrance key was taken at 8:10 PM. "
    "I did not authorize it. Someone bypassed the proper procedure.",

    "Can the security records establish who entered the study?",
    "They show movement through the archive wing between 9:05 and 9:55. "
    "Dr. Cross was registered there, but his exact movements are unknown."
);


// ============================================================
// SUSPECT 4: DR. ADRIAN CROSS
// ============================================================

setSuspect(&g->suspects[4],
    "Dr. Adrian Cross",
    "Archivist and restorer",
    "Adrian claims he spent the evening cataloguing documents in the "
    "archive wing. He denies having any reason to visit the study.",

    "How long have you known Alexander Whitmore?",
    "Several years. I restored and catalogued his historical documents. "
    "He valued my expertise.",

    "Were you aware of Alexander's recent investigation?",
    "I knew he was examining ownership documents. "
    "He kept the matter private, and I stayed out of it.",

    "Can anyone confirm that you remained in the archive wing?",
    "I was there for most of the evening. I may have stepped out "
    "to retrieve restoration materials, but I cannot recall when."

);}

void initializeGame(GameState *g)
{
    memset(g, 0, sizeof *g);
    g->screen = SCREEN_MENU;
    g->selected = -1;
    g->selectedQ = -1;
    g->labSel = -1;
    g->accused = -1;
    loadCaseData(g);
}
