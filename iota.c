#define A B[i+
#define F ;for(
#define I ;if(
#define K )break;
#define R return

char c[99],
     *T="AIKIDBL@A[@LBCBD3AERT3BD4C3"; // Step list indices (types 0-4 and 7), overlapping board setup data (from 5), then step lists (subtract '3'=51).

B[137], E, S, i;

D(x, y, p, e) {
	int f=128,t, j, d, m, v, b
	F ;f--;) { // Loop over squares looking for pieces.
		F j=T[(m=B[f])&7]-51,d=0;d=d>0 ? -d : T[j++]-51;) { // Loop over move steps for this piece.
			F t=f;m&S;) { // Loop over destination squares in this direction.
				// Illegal square or friendly capture?
				t+=d
				I t&(b=136) || (v=B[t])&S K

				// Special pawn logic.
				I m%8>6)	{
					I d>0 ^ S<33 | // Bad direction?
					   (d%2 ? !v & t!=e : v) // Diagonal without capture, or straight with?
						K

					I t==e) b=t^16; // Is this an en-passent capture?
				}

				// Other side left in check?
				I x==8 & v/16)
					R 0;

				// Make move.
				B[t]=m%128;
				B[f]=B[b]=0 // If en-passent capture, remove victim pawn.
				I m%8>6 & t%112<8)
					B[t]=p%14|S // Promotion.
				I m&16 && t-f-d)
					B[f+t>>1]=2|S,B[t+d-(d<0)]=0; // If castling also move rook.
				S^=96

				// Looking to make a move? (if our own move, make sure does not leave us in check)
				I x-998 ? t==y & f==x : D(8,0,0,9) &&
					printf("bestmove %c%i%c%i%c\n", f%16+97, f/16+1, t%16+97, t/16+1, B[t]-m&7?98:9))
					R E= m>>7 ? f+t>>1 : 9; // Set ep-target square if double pawn move.

				// Undo move.
				B[b]=15|S; // If en-passent capture, replace victim pawn.
				S^=96;
				B[f]=m;
				B[t]=v

				// Hit a piece or non-slider?
				// Also check for special cases of double initial pawn move or castling.
				I (v | m&8) && (f-x | t+d-y) && (m<128 | t^f^48) K
			}
		}
	}
	R 1;
}

main() {
	F ;~scanf("%s",c);fflush(i=0)) { // Loop, grabbing one word at a time and flushing output.
		I *c+c[3]==117) puts("id name i\nid author D\nuciok") // Reply to 'uci', but not 'ucinewgame'.
		I c[1]==115) puts("readyok") // Reply to 'isready', but not 'infinite'.
		F ;*c>111&i<8;++i) // Position command: reset board to start position.
			S=32,
			B[i]=(A 112]=T[i+5])-S, // Pieces.
			A S]=A 48]=A 64]=A 80]=0, // Empty rows.
			A 16]=E=175, // White pawns.
			A 96]=207; // Black pawns.
		D(*c+c[1]*16-881, c[2]+c[3]*16-881, c[4], E); // Try every word as a move.
	}
}
