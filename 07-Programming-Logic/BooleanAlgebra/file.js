const OR = (a, b) => {return a || b};
const AND = (a, b) =>{return a && b};
const NOT = (a) => {return !a};


function main(a,b,c,d){
    let s1 = NOT(a);
    let s2 = AND(s1,b,c);
    let s3 = OR(a,d);
    let s4 = NOT(s3);
    let s5 = AND(s2,s4);

    return console.log(s5);
}
const r = main(false, true, true, true);

//main(false, true, true, true);
//main(false,true,true,false);
//main(false, false, false, true);



function test(a,b,c,d){
    let x;
    x = NOT(a) && b&& c && ! (a||d);
    return console.log(x);
}


var arr = [
    test(false, true, true, true),
    test(false,true,true,false),
    test(false, false, false, true)
]