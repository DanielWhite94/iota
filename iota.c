// Piece codes: 2 pawn, 3 rook, 5 bishop, 6 knight, 7 queen, 12 king.
// Plus 16 for white, 32 for black and 64 for a pawn which has not moved.
// So 5&m is 0 only for pawns, m%2 is 1 only for sliders, and m&8 is set only for kings.
// A pawn has the lowest code, so any promotion raises it.

c[9], // Input word, four characters per int, so a move such as e2e4 is one int.
B['~~'], // Indexed by the text of a square: file+rank*256. Off-board is 0 and empty is 1.
S, // Side to move (16 or 32).
E, // En passant target square.
G, // Where the last move landed, so the victim if en passant.
H; // All pieces captured while testing for check, combined.

D(e) {
	int f, t, d, m, v, b, k, i=9e5;
	for(;--i>7e5;) // Loop over squares and steps at once, looking for pieces.
			// Loop over destination squares in this direction, until off-board or friendly capture.
			// i%56 gives d each of the 16 steps, and others which are no use. d*d%166%7 is then 0 for
			// diagonal steps, 1 along a rank, 6 along a file and 3 for knights. The others which
			// could stay on the board give 2 or 4. The letter there has bit n set if piece type n
			// can use the step.
			for(d=i%56*853%1109-595, m=B[t=f=i/56];"´˜@ œ"[d*d%166%7]>>m%8 & (m & -(v=B[t+=d]) & S && 5&m | // Pawns also need:
					// Diagonal with capture, or straight without? The right side is 0 for diagonal
					// steps, 1 for straight ones, and more than 1 for steps in the wrong direction.
					// (255, 256 and 257 are 40, 41 and 42 modulo 43. These have bit 32 but not 16,
					// and the reverse when negated.)
					// Also sets b to the victim's square if this is an en passant capture, else 1.
					v == (b= 5&m | t-e ? 1 : G) == (S+1 & d%43));

					// Stop (by clearing the colour bits of m) if we hit a piece or are a non-slider,
					// except for an unmoved pawn's first step (t%770 is 61-70 on ranks 3 and 6, and
					// over 300 elsewhere). When reading a move everything may slide, to allow
					// castling, as we only accept the move which was sent.
					m*= (m%2 | t%770<m | *c>3e4)/v)

				// Make move.
				// (t/50%9 is 0 only on the first and last ranks)
				B[t]= 5&m | t/50%9 ? m%64 : c[1]/2%5-~m, // Promotion?
				B[f]=B[b]=1, // If en passant capture, remove victim pawn.
				S^=48,
				k=f|t<<16,

				// Is this not the move we want? On 'go' we want any which does not leave us in check.
				(*c-'og' ? *c-k : e ? D(H=0), H&8 ||
					!printf("bestmove %.4s%c\n", &k, m<B[t]?98:9) : 1) ?

				// Undo move.
				B[b]=2|S, // If en passant capture, replace victim pawn.
				S^=48,
				B[f]=m,
				H|=B[t]=v : // Collect captures, to see if the king was one.

				// Keep move. Clearing e stops 'go' from finding another.
				(e=0,
				G=t,E= f+t>>m/64, // Set ep-target square if double pawn move.
				m&8 && t-f-d ? B[t-d]=m-9,B[t+d-!~d]=1 : 0); // If castling also move rook.
}

main() {
	for(;~scanf("%s",c); // Loop, grabbing one word at a time.
			*c-'icu' ? *c-'ersi' ? D(E) : // Try every other word as a move.
				puts("readyok") : // Reply to 'isready'.
				puts("id name i\nid author D\nuciok"), // Reply to 'uci'.
			fflush(*c=0)) // Flush output.
		if(*c>18e8) for(E=64;E--;) // Reset board to start position on 'startpos'.
			B[E+E/8*248+'1a']= E/16%3 ? 1 : "#&%',%&b"[E/8%7 ? 7 : E%7]-(S=~E&16);
}
