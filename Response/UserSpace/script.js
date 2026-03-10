let pages = document.getElementsByClassName("pages");
let btnStart = document.getElementById("start-game");
let inpPlayers = document.getElementsByClassName("inp");
let btnDone = document.getElementById("done");
let choose = document.createElement("div");
let selectPlayer = document.createElement("span");
let symbols = [document.createElement("span"), document.createElement("span")];

window.onload = () => {
	pages[0].style.display = "flex";
	pages[1].style.display = "none";
	pages[2].style.display = "none";
};

btnStart.onclick = () => {
	pages[0].style.display = "none";
	pages[1].style.display = "flex";
	pages[2].style.display = "none";
	inpPlayers[0].focus();
};

inpPlayers[0].onfocus = () => {
	choose.remove();
}

inpPlayers[1].onfocus = () => {
	choose.remove();
}

btnDone.onclick = () => {
	if (isInputValid() === true)
		createChildren();
	else
		createPopup();
};

function isInputValid() {
	let p1 = inpPlayers[0].value;
	let p2 = inpPlayers[1].value;

	if (p1.length > 15 || !p1.length || p2.length > 15 || !p2.length)
		return false;
	if (isAlphabetical(p1) === false || isAlphabetical(p2) === false)
		return false;
	if (p1 === p2)
		return false;
	return true;
}

function isAlphabetical(str) {
	for (let i = 0; i < str.length; i++) {
		if ((str[i] < 'a' || str[i] > 'z') && (str[i] < 'A' || str[i] > 'Z'))
			return false;
	}
	return true;
}

function createPopup() {
	let div = document.createElement("div");
	let popup = document.createElement("div");
	let wrong = document.createElement("h1");
	let mssg = document.createElement("p");

	div.className = "popup";
	wrong.innerHTML = "X"
	mssg.innerHTML = "Invalid Input<br>Must Be <strong><i>Alphabetical</i></strong> and Maximum Characters Is 15";
	div.appendChild(popup);
	popup.appendChild(wrong);
	popup.appendChild(mssg);
	document.body.appendChild(div);
	div.onclick = () => {
		div.remove();
	}
}

function createChildren() {

	selectPlayer.innerHTML = `'${inpPlayers[0].value}' Choose:`;
	selectPlayer.style.color = "#fff";
	selectPlayer.style.fontSize = "25px";
	symbols[0].className = `symbol`;
	symbols[0].innerHTML = `X`;
	symbols[0].style.color = "#f00";
	symbols[1].className = `symbol`;
	symbols[1].innerHTML = `O`;
	symbols[1].style.color = "#0f0";
	for (let i = 0; i < symbols.length; i++) {
		symbols[i].style.cursor = "pointer";
		symbols[i].style.fontSize = "25px";
		symbols[i].style.padding = "10px 15px";
		symbols[i].style.marginLeft = "30px";
		symbols[i].style.border = `solid ${symbols[i].style.color} 3px`;
		symbols[i].style.borderRadius = `8px`;
		symbols[i].style.fontWeight = `600`;
		symbols[i].style.transition = "0.1s";
	}
	choose.className = "choose";
	choose.appendChild(selectPlayer);
	choose.appendChild(symbols[0]);
	choose.appendChild(symbols[1]);
	pages[1].appendChild(choose);
}

let title = document.createElement("h1");
let game = document.createElement("div");

game.className = "game";

for (let i = 0; i < symbols.length; i++) {
	symbols[i].onclick = () => {
		let infoPlayers = [];
		pages[0].style.display = "none";
		pages[1].style.display = "none";
		pages[2].style.display = "flex";
		infoPlayers.push({ name: inpPlayers[0].value, symbol: symbols[i].innerHTML });
		if (symbols[i].innerHTML === "X")
			infoPlayers.push({ name: inpPlayers[1].value, symbol: "O" });
		else
			infoPlayers.push({ name: inpPlayers[1].value, symbol: "X" });
		pages[2].appendChild(title);
		createSquares(infoPlayers);
	}
}

function createSquares(infoPlayers) {
	for (let i = 0; i < 9; i++) {
		let square = document.createElement("div");
		square.className = "square";
		game.append(square);
	}
	pages[2].appendChild(game);
	startGame(infoPlayers);
}

let	CTRL = false;
let restart = document.createElement("button");
restart.innerHTML = "Restart";
restart.className = "restart";

function startGame(infoPlayers) {
	let s = 0;
	title.innerHTML = `Play ${infoPlayers[s].name}`;
	for (let i = 0; i < 9; i++) {
		//#	fill Div
		game.children[i].onclick = () => {
			if (game.children[i].innerHTML !== "" || CTRL)
				return ;
			game.children[i].innerHTML = infoPlayers[s].symbol;
			checkWinner(s, infoPlayers);
			if (!CTRL)
				checkDraw();
			if (CTRL)
			{
				pages[2].appendChild(restart);
				return ;
			}
			s = (s + 1) % 2;
			title.innerHTML = `Play ${infoPlayers[s].name}`;
		}
	}
}

function checkWinner(s, infoPlayers) {
	//*	check rows-------------------------
	if (game.children[0].innerHTML == game.children[1].innerHTML && game.children[1].innerHTML == game.children[2].innerHTML && game.children[2].innerHTML !== "") {
		title.innerHTML = `Winner is ${infoPlayers[s].name}`;
		changeColor(0, 1, 2);
		CTRL = true;
	}
	else if (game.children[3].innerHTML == game.children[4].innerHTML && game.children[4].innerHTML == game.children[5].innerHTML && game.children[5].innerHTML !== "") {
		title.innerHTML = `Winner is ${infoPlayers[s].name}`;
		changeColor(3, 4, 5);
		CTRL = true;
	}
	else if (game.children[6].innerHTML == game.children[7].innerHTML && game.children[7].innerHTML == game.children[8].innerHTML && game.children[8].innerHTML !== "") {
		title.innerHTML = `Winner is ${infoPlayers[s].name}`;
		changeColor(6, 7, 8);
		CTRL = true;
	}
	//*	check columns-------------------------
	else if (game.children[0].innerHTML == game.children[3].innerHTML && game.children[3].innerHTML == game.children[6].innerHTML && game.children[6].innerHTML !== "") {
		title.innerHTML = `Winner is ${infoPlayers[s].name}`;
		changeColor(0, 3, 6);
		CTRL = true;
	}
	else if (game.children[1].innerHTML == game.children[4].innerHTML && game.children[4].innerHTML == game.children[7].innerHTML && game.children[7].innerHTML !== "") {
		title.innerHTML = `Winner is ${infoPlayers[s].name}`;
		changeColor(1, 4, 7);
		CTRL = true;
	}
	else if (game.children[2].innerHTML == game.children[5].innerHTML && game.children[5].innerHTML == game.children[8].innerHTML && game.children[8].innerHTML !== "") {
		title.innerHTML = `Winner is ${infoPlayers[s].name}`;
		changeColor(2, 5, 8);
		CTRL = true;
	}
	//*	check slanted-------------------------
	else if (game.children[0].innerHTML == game.children[4].innerHTML && game.children[4].innerHTML == game.children[8].innerHTML && game.children[8].innerHTML !== "") {
		title.innerHTML = `Winner is ${infoPlayers[s].name}`;
		changeColor(0, 4, 8);
		CTRL = true;
	}
	else if (game.children[2].innerHTML == game.children[4].innerHTML && game.children[4].innerHTML == game.children[6].innerHTML && game.children[6].innerHTML !== "") {
		title.innerHTML = `Winner is ${infoPlayers[s].name}`;
		changeColor(2, 4, 6);
		CTRL = true;
	}
}


function checkDraw()
{
	for (let i = 0; i < game.children.length; i++) {
		if (game.children[i].innerHTML === "")
			return false;
	}
	title.innerHTML = `Draw`;
	CTRL = true;
	return true;
}

function changeColor(n1, n2, n3)
{
	game.children[n1].style.backgroundColor = "black";
	game.children[n1].style.color = "white";
	game.children[n2].style.backgroundColor = "black";
	game.children[n2].style.color = "white";
	game.children[n3].style.backgroundColor = "black";
	game.children[n3].style.color = "white";
}

restart.onclick = () => {
	let childrenSize = pages[2].children.length;

	//^	Remove all squares
	for (let i = 0; i < 9; i++)
		game.removeChild(game.firstChild);
	//^	Remove children of pages[2]
	for (let i = 0; i < childrenSize; i++)
		pages[2].removeChild(pages[2].firstChild);
	pages[0].style.display = "none";
	pages[1].style.display = "flex";
	pages[2].style.display = "none";
	CTRL = false;
};