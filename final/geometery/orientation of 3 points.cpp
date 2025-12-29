void orientation(int x1, int y1, int x2,
int y2, int x3, int y3) {

    int val = ((y2 - y1) * (x3 - x2)) -
              ((x2 - x1) * (y3 - y2)) ;
    /*
     * =0->collinear
     * >0->clockwise
     * <0->counterclockwise
     */
}