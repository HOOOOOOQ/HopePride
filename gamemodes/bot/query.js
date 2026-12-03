const MySQL = require("mysql");
const def = require('./defines');

let g_SQL = MySQL.createPool(def.mysql)
g_SQL.getConnection((err, connect) => {
    if(connect) return console.log("\x1b[36m[MYSQL]: \x1b[0mDatabase MySql telah berhasil terhubung!");
    console.log("\x1b[36m[MYSQL]: \x1b[0mDatabase MySql tidak dapat terhubung!")
})

module.exports = g_SQL;