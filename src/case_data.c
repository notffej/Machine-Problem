/* ============================================================================
 *  case_data.c - THE STORY. Case File 05: The Last Piece.
 *  To change the case, edit only this file (and CULPRIT_INDEX in game.h).
 *
 *  Suspect order : 0 Eleanor, 1 Richard, 2 Victoria, 3 Thomas, 4 Dr. Adrian Cross
 *  Clue order    : 0 Burned Letter, 1 Pocket Watch, 2 USB Drive,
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

static void setSuspect(Suspect *s, const char *name, const char *role, const char *alibi,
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

    setClue(&g->clues[2], "The Black USB Drive",
        "A small black USB drive is wedged beneath the bookshelf. Its exterior "
        "shows minor scratches, and the device contains several audio files. "
        "Some files appear to have been deleted or damaged.",
        "LAB RESULT: The drive contains recordings from a concealed recording "
        "device planted by Victoria. A partially recovered audio fragment "
        "captures Alexander saying: \"The papers are false. I know what you "
        "have done. The board must hear of this before midnight.\" The recording "
        "does not clearly identify the person he was addressing.", 2);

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

    setSuspect(&g->suspects[0], "Eleanor", "Alexander's estranged wife",
        "I spent most of the evening in the drawing room. I was there from "
        "around 9:00 PM until I heard the commotion.",
        "When did you last speak with Alexander?",
        "Earlier that evening. We had little to say to each other that had "
        "not already been said.",
        "How would you describe your relationship recently?",
        "Difficult. Our marriage had been falling apart for some time. "
        "I would rather not discuss the details.",
        "Can anyone confirm where you were that evening?",
        "I spent most of the evening in the drawing room. I was alone for "
        "much of it, so I cannot offer you much more than my word.");

    setSuspect(&g->suspects[1], "Richard", "Alexander's business partner",
        "I left Alexander's company sometime after our disagreement and went "
        "out to the garden terrace. I remained there until the commotion.",
        "How was Alexander behaving that evening?",
        "Agitated. He had been preoccupied with something for days, but "
        "he wouldn't tell me what.",
        "Did anything unusual happen between the two of you?",
        "We had a light disagreement. Business matters. Nothing that should "
        "concern the police.",
        "Where did you go after your conversation?",
        "I needed some air, so I went out to the garden terrace. I stayed "
        "there for a while.");

    setSuspect(&g->suspects[2], "Victoria", "Alexander's financial secretary",
        "I was working in the second-floor accounts office for most of the "
        "evening. I left sometime before going to my room.",
        "What was your working relationship with Alexander like?",
        "He trusted me with his accounts. I handled his financial records "
        "and correspondence.",
        "Did you notice anything unusual about him recently?",
        "He seemed increasingly worried. He received visitors and made "
        "private arrangements, but I was never told the details.",
        "Did you leave your office during the evening?",
        "Briefly. I had some work to attend to elsewhere in the house. "
        "I returned shortly afterward.");

    setSuspect(&g->suspects[3], "Thomas", "Head of estate security",
        "I was carrying out my usual duties at the gatehouse and monitoring "
        "the estate's security systems. I remained there until the alarm.",
        "What were your responsibilities that evening?",
        "The usual security duties. Monitoring the grounds, checking the "
        "entrances, and keeping an eye on the estate.",
        "Did you notice anything unusual around the house?",
        "There was nothing particularly alarming at first. The household "
        "seemed quiet enough.",
        "Did everyone follow the estate's security procedures?",
        "As far as I knew. I cannot personally account for every person "
        "in the house.");

    setSuspect(&g->suspects[4], "Dr. Adrian Cross", "Archivist and restorer",
        "I was occupied with cataloguing documents in the archive wing "
        "throughout the evening. I had considerable work to finish.",
        "How long have you known Alexander?",
        "Several years. He was interested in historical collections and "
        "supported my restoration work.",
        "What was Alexander working on recently?",
        "He had become interested in certain historical documents. He was "
        "rather secretive about his latest research.",
        "Can you describe your activities that evening?",
        "I was occupied with my work in the archive wing. I had no reason "
        "to go elsewhere in the house. ");
}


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



