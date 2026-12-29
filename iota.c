#define A B[t
#define F for(

c[9], // Input word, four characters per int, so a move such as e2e4 is one int.
*T=L"A??DGCL@BY@LC3Ĳıĳ23Ĳ2İĴȱȳ2", // Step list indices (types 0-4 and 7), overlapping board setup data (from 5), then step lists (subtract 50).
B['~~'], // Indexed by the text of a square: file+rank*256. Off-board is 0 and empty is 1.
S, E, G, H;

D(e) {
	int f=2e4, t, j, d=0, m, v, b, k;
	F ;--f;) // Loop over squares looking for pieces.
		F j=T[B[f]&7]-50;d=d>0 ? -d : T[j++]-50;) // Loop over move steps for this piece.
			// Loop over destination squares in this direction, until off-board or friendly capture.
			F m=B[t=f];m&S && (v=A+=d]) && ~v&S && ~m%8 | // Pawns also need:
					d>0==S<33 & // Right direction?
					d+(v<2 & t!=e); // Diagonal with capture, or straight without? (tests the lowest bit)

					// Stop (by clearing the colour bits of m) if we hit a piece or are a non-slider,
					// but also check for special cases of castling or double initial pawn move.
					m*= *c>>16==t+d || v<2 && ~m&8 | m>127 & t-f==d)

				b= ~m%8 | t-e ? 0 : G, // Is this an en-passent capture?

				// Make move.
				A]= ~m%8 | t/256%7 ? m%128 : c[1]%13|S, // Promotion?
				B[f]=B[b]=1, // If en-passent capture, remove victim pawn.
				S^=96,
				k=f|t<<16,

				// Is this not the move we want? On 'go' we want any which does not leave us in check.
				(*c-'og' ? *c-k : e ? D(H=0), H&16 ||
					!printf("bestmove %.4s%c\n", &k, A]-m&7?98:9) : 1) ?

				// Undo move.
				B[b]=15|S, // If en-passent capture, replace victim pawn.
				S^=96,
				B[f]=m,
				H|=A]=v : // Collect captures, to see if the king was one.

				// Keep move. Clearing e stops 'go' from finding another.
				(e=0,
				G=t,E= f+t>>m/128, // Set ep-target square if double pawn move.
				m&16 && t-f-d ? A-d]=m-22,A+d-!~d]=1 : 0); // If castling also move rook.
}

main() {
	F ;~scanf("%s",c); // Loop, grabbing one word at a time.
			*c-'icu' ? *c-'ersi' ? D(E) : // Try every other word as a move.
				puts("readyok") : // Reply to 'isready'.
				puts("id name i\nid author D\nuciok"), // Reply to 'uci'.
			fflush(*c=0)) // Flush output.
		if(*c>18e8) F E=64;E--;) // Reset board to start position on 'startpos'.
			B[E+E/8*248+'1a']= E+16&32 ? 1 : (E/8%7 ? 207 : T[E%56+5])-(S=~E&32);
}
