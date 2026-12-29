#define F ;for(
#define I ;if(
#define K )break;
#define R return

char c[99],
     *T="AIKIDBL@A[@LBCBD3AERT3BD4C3"; // Step list indices (types 0-4 and 7), overlapping board setup data (from 5), then step lists (subtract '3'=51).

B[137], E, S, X, Y, i;

D(x, y, p, e) {
	int f=0,t, j, d, m, v, b
	F ;f<128;++f) { // Loop over squares looking for pieces.
		F j=T[(m=B[f])&7]-51,d=0;d<0 || (d=T[j++]-51);d=-d) { // Loop over move steps for this piece.
			F t=f;m&S;) { // Loop over destination squares in this direction.
				// Illegal square or friendly capture?
				t+=d
				I t&(b=136) || (v=B[t])&S K

				// Special pawn logic.
				I m%8>6)	{
					I d>0 ^ S==32 | // Bad direction?
					   (!v & d%2 & t!=e) | // Diagonal without capture?
					   !(d%2 | !v) // Straight with capture?
						K

					I t==e) b=t^16; // Is this an en-passent capture?
				}

				// Other side left in check?
				I x==8 && v&16)
					R 0;

				// Make move.
				B[t]=m%128;
				B[f]=B[b]=0 // If en-passent capture, remove victim pawn.
				I m%8>6 & (t<8 | t>103))
					B[t]=p%14|S; // Promotion.
				S^=96
				I m&16 && t-f-d)
					B[f+t>>1]=B[i=t+(d*3-1)/2],B[i]=0 // If castling also move rook.

				// Looking to make a move? (if our own move, make sure does not leave us in check)
				I t==y & f==x | (x==9 && D(8,0,0,9))) {
					X=f,Y=t;
					E= m%8>6&t!=f+d ? f+t>>1 : 9; // Set ep-target square if double pawn move.
					R B[t]-m&7; // Indicate if promotion has occured.
				}

				// Undo move.
				B[b]=15|S; // If en-passent capture, replace victim pawn.
				S^=96;
				B[f]=m;
				B[t]=v

				// Hit a piece or non-slider?
				// Also check for special cases of double initial pawn move or castling.
				I (v | m&8) && (~m&16 | f-x | t+d-y) && (~m&128 | t-f-d | d%2) K
			}
		}
	}
	R 1;
}

main() {
	F ;~scanf("%s",c);fflush(i=0)) { // Loop, grabbing one word at a time and flushing output.
		I *c+c[3]==117) puts("id name i\nid author D\nuciok") // Reply to 'uci', but not 'ucinewgame'.
		I c[1]==115) puts("readyok") // Reply to 'isready', but not 'infinite'.
		I *c-c[2]==103) // Go command (but not a move like g1f3). Make a move and print it.
			i=D(9, 0, 0, E),
			printf("bestmove %c%i%c%i%c\n", X%16+97, X/16+1, Y%16+97, Y/16+1, i?98:9)
		I *c==112) { // Position command.
			F S=32;i<8;B[i+++96]=207) // Reset board to start position.
				B[i]=(B[i+112]=T[i+5])-S, // Pieces.
				B[i+S]=B[i+48]=B[i+64]=B[i+80]=0, // Empty rows.
				B[i+16]=E=175; // White pawns.
		}
		D(*c+c[1]*16-881, c[2]+c[3]*16-881, c[4], E); // Try every word as a move.
	}
}
